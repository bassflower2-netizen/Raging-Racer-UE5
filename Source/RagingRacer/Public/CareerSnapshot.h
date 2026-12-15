#pragma once
#include "CareerUpgrades.h"

namespace RagingRacer
{
    // Versioned in-memory persistence contract. Disk encoding is separate.
    struct FCareerSnapshot
    {
        int32 SchemaVersion = 1;
        FGuid ProfileId;
        int64 Credits = 0;
        int64 Points[3] = {};
        TSet<FGuid> SettledRaces;
        TSet<FString> OwnedVehicles;
        TMap<FString, FVehicleUpgrades> InstalledUpgrades;
    };
}
