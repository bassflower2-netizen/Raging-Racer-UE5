#pragma once
#include "CareerProgress.h"

namespace RagingRacer
{
    // Minimal confirmed result, independent of the lifetime of a race session.
    struct FPendingRaceRecord
    {
        FGuid Race;
        FGuid Profile;
        FString World;
        FString Vehicle;
        int32 Rank = 0;
        int64 Credits = 0;
        FRecordedRaceTiming Timing;
        bool bHasRewardSummary=false;
        FRaceRewardSummary RewardSummary;

        bool IsValid() const
        {
            return Race.IsValid() && Profile.IsValid() && Rank >= 1 && Rank <= 4 && Credits >= 0
                && ((Timing.Rank==0&&Timing.RaceMs==0&&Timing.BestLapMs==0&&Timing.Split.IsValid()&&Timing.Split.GateCount==0)||(Timing.IsValid()&&Timing.Rank==Rank))
                && RewardSummary.IsConsistent() &&
                    (bHasRewardSummary?(RewardSummary.Total==Credits&&RewardSummary.DestructionCredits>=RewardSummary.Destructions&&
                        RewardSummary.PickupCredits>=RewardSummary.Pickups):RewardSummary.Total==0)
                && CanonicalCareerIndex(World,TEXT('P'))!=INDEX_NONE
                && CanonicalCareerIndex(Vehicle,TEXT('V'))!=INDEX_NONE;
        }

        bool Apply(FCareerProgress& Career) const
        {
            if (!IsValid() || Career.GetProfileId() != Profile) return false;
            if (Career.HasSettledRace(Race)) return true;
            return Career.CanEnterRace(World, Vehicle)
                && Career.Settle(Race, World, {Credits, PointsForRank(Rank)},Timing,bHasRewardSummary?&RewardSummary:nullptr);
        }
    };
}
