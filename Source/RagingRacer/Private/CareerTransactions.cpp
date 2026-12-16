#include "CareerTransactions.h"

namespace RagingRacer
{
    ESaveStatus FCareerTransactions::Load()
    {
        InspectedBackup.Reset();
        FCareerProgress Candidate;
        TArray<uint8> Bytes;
        const auto Status = Store.Load(Candidate, Bytes);
        if (Status == ESaveStatus::Valid)
        {
            Progress = MoveTemp(Candidate);
            Revision = MoveTemp(Bytes);
            bLoaded = true;
            bBlocked = false;
            return ReplayJournal();
        }
        else bBlocked = true;
        return Status;
    }

    ESaveStatus FCareerTransactions::CreateNew()
    {
        InspectedBackup.Reset();
        if (bLoaded || HasPendingFinish()) return ESaveStatus::Conflict;
        FPendingRaceRecord Existing;
        if (Journal.Load(Existing) != ESaveStatus::Missing) return ESaveStatus::Conflict;
        FCareerProgress Candidate;
        TArray<uint8> Empty, Bytes;
        const auto Status = Store.Save(Candidate, Empty, Bytes);
        if (Status == ESaveStatus::Valid)
        {
            Progress = MoveTemp(Candidate);
            Revision = MoveTemp(Bytes);
            bLoaded = true;
            bBlocked = false;
        }
        else bBlocked = true;
        return Status;
    }

    ESaveStatus FCareerTransactions::Commit(FCareerProgress& Candidate)
    {
        if (!IsReady()) return ESaveStatus::Conflict;
        TArray<uint8> Bytes;
        const auto Status = Store.Save(Candidate, Revision, Bytes);
        if (Status != ESaveStatus::Valid)
        {
            // A failed post-write verification may leave disk state uncertain.
            // Require explicit reload before any further mutation.
            bBlocked = true;
            return Status;
        }
        Progress = MoveTemp(Candidate);
        Revision = MoveTemp(Bytes);
        return ESaveStatus::Valid;
    }

    ESaveStatus FCareerTransactions::SelectDriver(const FString& Driver)
    {
        if(!IsReady()) return ESaveStatus::Conflict;
        if(Progress.GetDriverId()==Driver) return ESaveStatus::Valid;
        auto Candidate=Progress;
        if(!Candidate.SelectDriver(Driver)) return ESaveStatus::Invalid;
        return Commit(Candidate);
    }

    ESaveStatus FCareerTransactions::PurchaseVehicle(const FString& World, const FString& Vehicle)
    {
        if (!IsReady()) return ESaveStatus::Conflict;
        auto Candidate = Progress;
        if (!Candidate.PurchaseVehicle(World, Vehicle)) return ESaveStatus::Invalid;
        return Commit(Candidate);
    }

    ESaveStatus FCareerTransactions::PurchaseUpgrade(const FString& World, const FString& Vehicle, EUpgradeCategory Category)
    {
        if (!IsReady()) return ESaveStatus::Conflict;
        auto Candidate = Progress;
        if (!Candidate.PurchaseUpgrade(World, Vehicle, Category)) return ESaveStatus::Invalid;
        return Commit(Candidate);
    }

    ESaveStatus FCareerTransactions::FinishRace(FCareerRaceSession& Session, const FGuid& Race, int32 Rank,const FRecordedRaceTiming& Timing)
    {
        if (!IsReady()) return ESaveStatus::Conflict;
        auto Candidate = Progress;
        auto CandidateSession = Session;
        const FRecordedRaceTiming Recorded=Timing.IsValid()&&Timing.Rank==Rank?Timing:FRecordedRaceTiming{};
        if (!CandidateSession.Finish(Candidate, Race, Rank,Recorded)) return ESaveStatus::Invalid;
        FPendingRaceRecord Record;
        Record.Race = Race;
        Record.Profile = Progress.GetProfileId();
        Record.World = Session.GetWorld();
        Record.Vehicle = Session.GetVehicle();
        Record.Rank = Rank;
        Record.Credits = Session.GetCredits();
        Record.Timing=Recorded;
        Record.bHasRewardSummary=true;
        Record.RewardSummary=Session.GetRewardSummary();
        auto Status = Journal.Stage(Record);
        if (Status == ESaveStatus::Valid)
        {
            Status = Commit(Candidate);
            if (Status == ESaveStatus::Valid)
            {
                const auto Cleanup = Journal.ClearSettled(Progress);
                if (Cleanup != ESaveStatus::Valid && Cleanup != ESaveStatus::Missing)
                    Status = Cleanup;
            }
        }
        if (Status == ESaveStatus::Valid) Session = MoveTemp(CandidateSession);
        else
        {
            bBlocked = true;
            PendingRace = Race;
            PendingProfile = Progress.GetProfileId();
            PendingRank = Rank;
            PendingTiming=Recorded;
            Session.SealPendingFinish();
            PendingSession = Session;
        }
        return Status;
    }

    ESaveStatus FCareerTransactions::InspectBackup(FCareerProgress& Out)
    {
        InspectedBackup.Reset();
        return Store.LoadBackup(Out, InspectedBackup);
    }

    ESaveStatus FCareerTransactions::RecoverInspectedBackup()
    {
        if (InspectedBackup.IsEmpty() || HasPendingFinish()) return ESaveStatus::Conflict;
        FCareerProgress Candidate;
        TArray<uint8> Bytes;
        const auto Status = Store.RecoverBackup(InspectedBackup, Candidate, Bytes);
        InspectedBackup.Reset();
        if (Status == ESaveStatus::Valid)
        {
            Progress = MoveTemp(Candidate);
            Revision = MoveTemp(Bytes);
            bLoaded = true;
            bBlocked = false;
            return ReplayJournal();
        }
        else bBlocked = true;
        return Status;
    }

    ESaveStatus FCareerTransactions::RetryPendingFinish(FCareerRaceSession& Session)
    {
        if (!HasPendingFinish() || Session.GetRaceId() != PendingRace) return ESaveStatus::Conflict;
        const auto Status = Load();
        if (Status != ESaveStatus::Valid) return Status;
        if (Progress.GetProfileId() != PendingProfile) return ESaveStatus::Conflict;
        if (Progress.HasSettledRace(PendingRace))
        {
            // Previous write reached disk despite an ambiguous return status.
            Session.Abort();
            PendingSession = FCareerRaceSession();
            PendingRace.Invalidate();
            PendingProfile.Invalidate();
            PendingRank = 0; PendingTiming={};
            return ESaveStatus::Valid;
        }
        // Retry using the sealed internal copy, not mutable caller state.
        auto Candidate = Progress;
        auto CandidateSession = PendingSession;
        if (!CandidateSession.Finish(Candidate, PendingRace, PendingRank,PendingTiming))
            return ESaveStatus::Conflict;
        FPendingRaceRecord Record;
        Record.Race = PendingRace;
        Record.Profile = PendingProfile;
        Record.World = PendingSession.GetWorld();
        Record.Vehicle = PendingSession.GetVehicle();
        Record.Rank = PendingRank;
        Record.Credits = PendingSession.GetCredits();
        Record.Timing=PendingTiming;
        Record.bHasRewardSummary=true;
        Record.RewardSummary=PendingSession.GetRewardSummary();
        const auto StageStatus = Journal.Stage(Record);
        if (StageStatus != ESaveStatus::Valid) { bBlocked = true; return StageStatus; }
        TArray<uint8> Bytes;
        const auto WriteStatus = Store.Save(Candidate, Revision, Bytes);
        if (WriteStatus != ESaveStatus::Valid)
        {
            bBlocked = true;
            return WriteStatus;
        }
        Progress = MoveTemp(Candidate);
        Revision = MoveTemp(Bytes);
        const auto Cleanup = Journal.ClearSettled(Progress);
        if (Cleanup != ESaveStatus::Valid && Cleanup != ESaveStatus::Missing)
        {
            bBlocked = true;
            return Cleanup;
        }
        Session = MoveTemp(CandidateSession);
        PendingSession = FCareerRaceSession();
        PendingRace.Invalidate();
        PendingProfile.Invalidate();
        PendingRank = 0; PendingTiming={};
        bBlocked = false;
        return ESaveStatus::Valid;
    }

    ESaveStatus FCareerTransactions::ReplayJournal()
    {
        FPendingRaceRecord Record;
        const auto Status = Journal.Load(Record);
        if (Status == ESaveStatus::Missing) return ESaveStatus::Valid;
        if (Status != ESaveStatus::Valid) { bBlocked = true; return Status; }
        auto Candidate = Progress;
        if (!Record.Apply(Candidate)) { bBlocked = true; return ESaveStatus::Conflict; }
        if (!Progress.HasSettledRace(Record.Race))
        {
            TArray<uint8> Bytes;
            const auto WriteStatus = Store.Save(Candidate, Revision, Bytes);
            if (WriteStatus != ESaveStatus::Valid) { bBlocked = true; return WriteStatus; }
            Progress = MoveTemp(Candidate);
            Revision = MoveTemp(Bytes);
        }
        const auto Cleanup = Journal.ClearSettled(Progress);
        if (Cleanup != ESaveStatus::Valid && Cleanup != ESaveStatus::Missing)
        {
            bBlocked = true;
            return Cleanup;
        }
        return ESaveStatus::Valid;
    }
}
