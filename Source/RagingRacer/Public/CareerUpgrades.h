#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    enum class EUpgradeCategory : uint8 { Engine, Traction, Offense, Defense, Count };
    // Inherited prototype balance: one purchasable level per category.
    inline constexpr int32 UpgradePrices[] = {40, 30, 50, 45};
    struct FVehicleUpgrades
    {
        uint8 Levels[4] = {};
        uint8 GetLevel(EUpgradeCategory Category) const
        {
            const uint8 I = static_cast<uint8>(Category);
            return I < 4 ? Levels[I] : 0;
        }
    };
    inline double UpgradeMultiplier(const FVehicleUpgrades& Upgrades, EUpgradeCategory Category)
    {
        return Upgrades.GetLevel(Category) == 1 ? 1.1 : 1.0;
    }
}
