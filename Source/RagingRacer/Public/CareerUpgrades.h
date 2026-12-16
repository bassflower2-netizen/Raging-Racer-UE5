#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    enum class EUpgradeCategory : uint8 { Engine, Traction, Offense, Defense, Count };
    inline constexpr uint8 MaxUpgradeLevel = 5;
    inline constexpr int32 UpgradePrices[] = {40, 30, 50, 45};
    inline constexpr int32 UpgradeTierPrices[4][MaxUpgradeLevel] = {
        {40,80,120,180,250}, {30,60,90,135,190},
        {50,100,150,225,315}, {45,90,135,200,280}
    };
    inline int32 NextUpgradePrice(EUpgradeCategory Category,uint8 CurrentLevel)
    {
        const uint8 I=static_cast<uint8>(Category);
        return I<4 && CurrentLevel<MaxUpgradeLevel ? UpgradeTierPrices[I][CurrentLevel] : 0;
    }
    struct FVehicleUpgrades
    {
        uint8 Levels[4] = {};
        uint8 GetLevel(EUpgradeCategory Category) const
        {
            const uint8 I = static_cast<uint8>(Category);
            return I < 4 ? Levels[I] : 0;
        }
    };
    inline constexpr int32 MaxChassisUpgradeTiers=4*MaxUpgradeLevel;
    struct FUpgradePortfolio
    {
        int32 Installed=0,Invested=0,Remaining=0;
    };
    inline FUpgradePortfolio SummarizeUpgrades(const FVehicleUpgrades& Upgrades)
    {
        FUpgradePortfolio Result;
        for(uint8 I=0;I<4;++I)
        {
            const uint8 Level=Upgrades.GetLevel(static_cast<EUpgradeCategory>(I));
            if(Level>MaxUpgradeLevel)return {};
            Result.Installed+=Level;
            for(uint8 Tier=0;Tier<MaxUpgradeLevel;++Tier)
            {
                if(Tier<Level)Result.Invested+=UpgradeTierPrices[I][Tier];
                else Result.Remaining+=UpgradeTierPrices[I][Tier];
            }
        }
        return Result;
    }
    inline double UpgradeMultiplier(const FVehicleUpgrades& Upgrades, EUpgradeCategory Category)
    {
        const uint8 Level=Upgrades.GetLevel(Category);
        return Level<=MaxUpgradeLevel ? (100+10*Level)/100.0 : 1.0;
    }
}
