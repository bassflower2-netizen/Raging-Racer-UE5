#pragma once
#include "CareerUpgrades.h"
#include "CareerTrackRecords.h"
#include "CareerCombatRecords.h"

namespace RagingRacer
{
    inline constexpr int32 CareerWorldCount = 12;
    inline constexpr int32 CareerSchemaVersion = 8;
    inline constexpr int32 LegacyCareerWorldCount = 3;
    inline constexpr int32 SecondCareerWorldCount = 4;
    inline int32 CareerSlotsForSchema(int32 Schema)
    {
        return Schema == 1 ? LegacyCareerWorldCount : Schema == 2 ? SecondCareerWorldCount :
            (Schema == 3 || Schema == 4 || Schema == 5 || Schema == 6 || Schema == 7 || Schema == CareerSchemaVersion) ? CareerWorldCount : 0;
    }
    inline uint8 CareerUpgradeLimitForSchema(int32 Schema)
    {
        return Schema>=5 ? MaxUpgradeLevel : 1;
    }
    inline int32 CanonicalCareerIndex(const FString& Id,TCHAR Prefix)
    {
        if (Id.Len()!=3 || Id[0]!=Prefix || Id[1]<'0' || Id[1]>'9' || Id[2]<'0' || Id[2]>'9') return INDEX_NONE;
        const int32 Slot=(Id[1]-'0')*10+Id[2]-'0';
        return Slot>=1 && Slot<=CareerWorldCount ? Slot-1 : INDEX_NONE;
    }
    // Versioned in-memory persistence contract. Disk encoding is separate.
    struct FCareerSnapshot
    {
        int32 SchemaVersion = CareerSchemaVersion;
        FGuid ProfileId;
        int64 Credits = 0;
        FString DriverId = TEXT("D01");
        int64 Points[CareerWorldCount] = {};
        FCareerTrackRecords TrackRecords[CareerWorldCount] = {};
        FCareerCombatRecords CombatRecords[CareerWorldCount] = {};
        TSet<FGuid> SettledRaces;
        TSet<FString> OwnedVehicles;
        TMap<FString, FVehicleUpgrades> InstalledUpgrades;
    };
}
