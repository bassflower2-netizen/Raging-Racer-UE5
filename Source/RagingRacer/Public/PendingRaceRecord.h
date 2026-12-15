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

        bool IsValid() const
        {
            return Race.IsValid() && Profile.IsValid() && Rank > 0 && Credits >= 0
                && (World == TEXT("P01") || World == TEXT("P02") || World == TEXT("P03") || World == TEXT("P04"))
                && (Vehicle == TEXT("V01") || Vehicle == TEXT("V02") || Vehicle == TEXT("V03") || Vehicle == TEXT("V04"));
        }

        bool Apply(FCareerProgress& Career) const
        {
            if (!IsValid() || Career.GetProfileId() != Profile) return false;
            if (Career.HasSettledRace(Race)) return true;
            return Career.CanEnterRace(World, Vehicle)
                && Career.Settle(Race, World, {Credits, PointsForRank(Rank)});
        }
    };
}
