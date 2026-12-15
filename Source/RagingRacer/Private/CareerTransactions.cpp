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
        }
        else bBlocked = true;
        return Status;
    }

    ESaveStatus FCareerTransactions::CreateNew()
    {
        InspectedBackup.Reset();
        if (bLoaded || HasPendingFinish()) return ESaveStatus::Conflict;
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

    ESaveStatus FCareerTransactions::FinishRace(FCareerRaceSession& Session, const FGuid& Race, int32 Rank)
    {
        if (!IsReady()) return ESaveStatus::Conflict;
        auto Candidate = Progress;
        auto CandidateSession = Session;
        if (!CandidateSession.Finish(Candidate, Race, Rank)) return ESaveStatus::Invalid;
        const auto Status = Commit(Candidate);
        if (Status == ESaveStatus::Valid) Session = MoveTemp(CandidateSession);
        else
        {
            PendingRace = Race;
            PendingProfile = Progress.GetProfileId();
            PendingRank = Rank;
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
            PendingRank = 0;
            return ESaveStatus::Valid;
        }
        // Retry using the sealed internal copy, not mutable caller state.
        auto Candidate = Progress;
        auto CandidateSession = PendingSession;
        if (!CandidateSession.Finish(Candidate, PendingRace, PendingRank))
            return ESaveStatus::Conflict;
        TArray<uint8> Bytes;
        const auto WriteStatus = Store.Save(Candidate, Revision, Bytes);
        if (WriteStatus != ESaveStatus::Valid)
        {
            bBlocked = true;
            return WriteStatus;
        }
        Progress = MoveTemp(Candidate);
        Revision = MoveTemp(Bytes);
        Session = MoveTemp(CandidateSession);
        PendingSession = FCareerRaceSession();
        PendingRace.Invalidate();
        PendingProfile.Invalidate();
        PendingRank = 0;
        bBlocked = false;
        return ESaveStatus::Valid;
    }
}
