#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    constexpr int32 QualificationThreshold = 50; // Provisional test balance.
    constexpr int32 PointsForRank(int32 Rank)
    {
        return Rank == 1 ? 10 : Rank == 2 ? 9 : Rank == 3 ? 8 : 0;
    }
    constexpr bool IsQualified(int32 Points) { return Points >= QualificationThreshold; }
}
