#pragma once
#include "ArcadeDriveState.h"
#include "CareerUpgrades.h"

namespace RagingRacer
{
    // Provisional surface coefficients, not final balance or canonical driver stats.
    struct FWorldDriveProfile
    {
        double Grip = 1;
        double Brake = 1;
        double Acceleration = 1;
        double Coast = 1;
    };
    inline bool ResolveWorldDrive(const FString& World, const FString& Vehicle, FWorldDriveProfile& Out)
    {
        if (Vehicle != TEXT("V01") && Vehicle != TEXT("V02")) return false;
        if (World == TEXT("P01"))
        {
            Out = Vehicle == TEXT("V01") ? FWorldDriveProfile{} : FWorldDriveProfile{0.85,0.9,0.9,1.0};
            return true;
        }
        if (World == TEXT("P02"))
        {
            Out = Vehicle == TEXT("V02") ? FWorldDriveProfile{0.80,0.85,0.95,0.8} :
                FWorldDriveProfile{0.35,0.55,0.75,0.6};
            return true;
        }
        return false;
    }
    inline FArcadeDriveTuning ComposeDriveTuning(const FArcadeDriveTuning& Base,
        const FWorldDriveProfile& Surface, const FVehicleUpgrades& Upgrades)
    {
        auto Result = Base;
        const double Engine = UpgradeMultiplier(Upgrades,EUpgradeCategory::Engine);
        Result.MaxSpeed *= Engine;
        Result.Acceleration *= Surface.Acceleration * Engine;
        Result.Brake *= Surface.Brake;
        Result.Coast *= Surface.Coast;
        Result.Grip *= Surface.Grip * UpgradeMultiplier(Upgrades,EUpgradeCategory::Traction);
        return Result;
    }
}
