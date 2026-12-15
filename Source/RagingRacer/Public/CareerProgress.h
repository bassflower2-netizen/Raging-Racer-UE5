#pragma once
#include "RaceLedger.h"
#include "CareerUpgrades.h"

namespace RagingRacer
{
    // Provisional three-world test progression, inherited from Godot 0.0.71.
    // No implied final order for the remaining nine planets.
    class FCareerProgress
    {
        int64 Credits = 0;
        int64 Points[3] = {};
        TSet<FGuid> SettledRaces;
        TSet<FString> OwnedVehicles = { TEXT("V01") };
        TMap<FString, FVehicleUpgrades> InstalledUpgrades;
        static int32 WorldIndex(const FString& World)
        {
            if (World == TEXT("P01")) return 0;
            if (World == TEXT("P02")) return 1;
            if (World == TEXT("P03")) return 2;
            return INDEX_NONE;
        }
    public:
        int64 GetCredits() const { return Credits; }
        int64 GetPoints(const FString& World) const
        {
            const int32 Index = WorldIndex(World);
            return Index == INDEX_NONE ? 0 : Points[Index];
        }
        bool IsUnlocked(const FString& World) const
        {
            const int32 Index = WorldIndex(World);
            if (Index == INDEX_NONE) return false;
            for (int32 I = 0; I < Index; ++I)
                if (Points[I] < QualificationThreshold) return false;
            return true;
        }
        bool OwnsVehicle(const FString& Vehicle) const { return OwnedVehicles.Contains(Vehicle); }
        // Provisional dealer offers from the pinned Godot test career.
        int64 GetOfferPrice(const FString& World, const FString& Vehicle) const
        {
            if (!IsUnlocked(World) || OwnsVehicle(Vehicle)) return 0;
            if (World == TEXT("P02") && Vehicle == TEXT("V02")) return 100;
            if (World == TEXT("P03") && Vehicle == TEXT("V03")) return 150;
            return 0;
        }
        bool PurchaseVehicle(const FString& World, const FString& Vehicle)
        {
            const int64 Price = GetOfferPrice(World, Vehicle);
            if (Price <= 0 || Credits < Price) return false;
            Credits -= Price;
            OwnedVehicles.Add(Vehicle);
            return true;
        }
        bool CanEnterRace(const FString& World, const FString& Vehicle) const
        {
            // All owned test chassis are allowed on unlocked test worlds.
            return IsUnlocked(World) && OwnsVehicle(Vehicle);
        }
        FVehicleUpgrades GetUpgrades(const FString& Vehicle) const
        {
            if (const auto* Found = InstalledUpgrades.Find(Vehicle)) return *Found;
            return {};
        }
        int32 GetUpgradePrice(const FString& World, const FString& Vehicle, EUpgradeCategory Category) const
        {
            const uint8 I = static_cast<uint8>(Category);
            if (I >= 4 || !CanEnterRace(World, Vehicle) || GetUpgrades(Vehicle).GetLevel(Category) != 0) return 0;
            return UpgradePrices[I];
        }
        bool PurchaseUpgrade(const FString& World, const FString& Vehicle, EUpgradeCategory Category)
        {
            const int32 Price = GetUpgradePrice(World, Vehicle, Category);
            if (Price <= 0 || Credits < Price) return false;
            Credits -= Price;
            InstalledUpgrades.FindOrAdd(Vehicle).Levels[static_cast<uint8>(Category)] = 1;
            return true;
        }
        // Only a trusted, successfully finished career ledger may supply this reward.
        // Race/world binding and durable atomic settlement belong to the session/save layer.
        bool Settle(const FGuid& Race, const FString& World, const FRaceReward& Reward)
        {
            const int32 Index = WorldIndex(World);
            const int32 P = Reward.CareerPoints;
            if (!Race.IsValid() || SettledRaces.Contains(Race) || !IsUnlocked(World)
                || Reward.Credits < 0 || (P != 0 && P != 8 && P != 9 && P != 10)
                || Credits > MAX_int64 - Reward.Credits || Points[Index] > MAX_int64 - P)
                return false;
            Credits += Reward.Credits;
            Points[Index] += P;
            SettledRaces.Add(Race);
            return true;
        }
    };
}
