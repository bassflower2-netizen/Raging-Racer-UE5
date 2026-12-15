#pragma once
#include "CareerUpgrades.h"

namespace RagingRacer
{
    inline constexpr int32 CareerWorldCount = 4;
    inline constexpr int32 CareerSchemaVersion = 2;
    inline constexpr int32 LegacyCareerWorldCount = 3;
    // Versioned in-memory persistence contract. Disk encoding is separate.
    struct FCareerSnapshot
    {
        int32 SchemaVersion = CareerSchemaVersion;
        FGuid ProfileId;
        int64 Credits = 0;
        int64 Points[CareerWorldCount] = {};
        TSet<FGuid> SettledRaces;
        TSet<FString> OwnedVehicles;
        TMap<FString, FVehicleUpgrades> InstalledUpgrades;
    };
}
