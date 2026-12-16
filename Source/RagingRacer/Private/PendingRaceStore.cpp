#include "PendingRaceStore.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

namespace RagingRacer
{
    namespace
    {
        ESaveStatus ReadRecord(const FString& Path, FPendingRaceRecord& Out, TArray<uint8>& Bytes)
        {
            auto& FM = IFileManager::Get();
            if (!FM.FileExists(*Path)) return ESaveStatus::Missing;
            const int64 Size=FM.FileSize(*Path);
            if(Size!=60&&Size!=68&&Size!=68+8+4*MaxSavedSplitGates&&Size!=68+8+4*MaxSavedSplitGates+28)return ESaveStatus::Invalid;
            TArray<uint8> Candidate;
            if (!FFileHelper::LoadFileToArray(Candidate, *Path)) return ESaveStatus::IOError;
            if (!FPendingRaceCodec::Decode(Candidate, Out)) return ESaveStatus::Invalid;
            Bytes = MoveTemp(Candidate);
            return ESaveStatus::Valid;
        }
    }

    ESaveStatus FPendingRaceStore::Load(FPendingRaceRecord& Out) const
    {
        TArray<uint8> Bytes;
        return ReadRecord(Path, Out, Bytes);
    }

    ESaveStatus FPendingRaceStore::Stage(const FPendingRaceRecord& Record) const
    {
        TArray<uint8> Candidate, Existing;
        if (!FPendingRaceCodec::Encode(Record, Candidate)) return ESaveStatus::Invalid;
        FPendingRaceRecord Verify;
        const auto Status = ReadRecord(Path, Verify, Existing);
        if (Status == ESaveStatus::Valid)
            return Verify.Race==Record.Race && Verify.Profile==Record.Profile && Verify.World==Record.World &&
                Verify.Vehicle==Record.Vehicle && Verify.Rank==Record.Rank && Verify.Credits==Record.Credits &&
                Verify.Timing.Rank==Record.Timing.Rank&&Verify.Timing.RaceMs==Record.Timing.RaceMs&&Verify.Timing.BestLapMs==Record.Timing.BestLapMs&&Verify.Timing.Split.Equals(Record.Timing.Split)&&
                Verify.bHasRewardSummary==Record.bHasRewardSummary&&
                Verify.RewardSummary.Destructions==Record.RewardSummary.Destructions&&
                Verify.RewardSummary.DestructionCredits==Record.RewardSummary.DestructionCredits&&
                Verify.RewardSummary.Pickups==Record.RewardSummary.Pickups&&
                Verify.RewardSummary.PickupCredits==Record.RewardSummary.PickupCredits
                ? ESaveStatus::Valid : ESaveStatus::Conflict;
        if (Status != ESaveStatus::Missing) return Status;
        auto& FM = IFileManager::Get();
        const FString Dir = FPaths::GetPath(Path);
        if (!Dir.IsEmpty() && !FM.DirectoryExists(*Dir) && !FM.MakeDirectory(*Dir, true))
            return ESaveStatus::IOError;
        const FString Temp = Path + TEXT(".tmp");
        if (!FFileHelper::SaveArrayToFile(Candidate, *Temp)) return ESaveStatus::IOError;
        TArray<uint8> Verified;
        if (ReadRecord(Temp, Verify, Verified) != ESaveStatus::Valid || Verified != Candidate)
            return ESaveStatus::IOError;
        if (!FM.Move(*Path, *Temp, false, false)) return ESaveStatus::IOError;
        Verified.Reset();
        if (ReadRecord(Path, Verify, Verified) != ESaveStatus::Valid || Verified != Candidate)
            return ESaveStatus::IOError;
        return ESaveStatus::Valid;
    }

    ESaveStatus FPendingRaceStore::ClearSettled(const FCareerProgress& PersistedCareer) const
    {
        FPendingRaceRecord Record;
        const auto Status = Load(Record);
        if (Status != ESaveStatus::Valid) return Status;
        if (PersistedCareer.GetProfileId() != Record.Profile ||
            !PersistedCareer.HasSettledRace(Record.Race)) return ESaveStatus::Conflict;
        return IFileManager::Get().Delete(*Path, true, false)
            ? ESaveStatus::Valid : ESaveStatus::IOError;
    }
}
