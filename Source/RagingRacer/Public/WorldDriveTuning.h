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
        double MaxSpeed = 1;
        bool bMud = false;
    };
    inline bool ResolveWorldDrive(const FString& World, const FString& Vehicle, FWorldDriveProfile& Out)
    {
        if (Vehicle != TEXT("V01") && Vehicle != TEXT("V02") && Vehicle != TEXT("V03")) return false;
        if (World == TEXT("P01"))
        {
            if (Vehicle == TEXT("V03")) { Out = {0.80,0.90,0.80,1.1,0.85,false}; return true; }
            Out = Vehicle == TEXT("V01") ? FWorldDriveProfile{} : FWorldDriveProfile{0.85,0.9,0.9,1.0};
            return true;
        }
        if (World == TEXT("P02"))
        {
            if (Vehicle == TEXT("V03")) { Out = {0.45,0.65,0.70,0.8,0.80,false}; return true; }
            Out = Vehicle == TEXT("V02") ? FWorldDriveProfile{0.80,0.85,0.95,0.8} :
                FWorldDriveProfile{0.35,0.55,0.75,0.6};
            return true;
        }
        if (World == TEXT("P03"))
        {
            if (Vehicle == TEXT("V03")) Out = {0.90,0.90,0.85,1.15,0.90,true};
            else if (Vehicle == TEXT("V01")) Out = {0.50,0.75,0.55,1.7,0.65,true};
            else Out = {0.40,0.70,0.50,1.8,0.60,true};
            return true;
        }
        return false;
    }
    inline FWorldDriveProfile ApplyMudResistance(FWorldDriveProfile Surface, bool bActive)
    {
        if (Surface.bMud && bActive)
        {
            Surface.Grip = FMath::Max(Surface.Grip,1.0);
            Surface.Acceleration = FMath::Max(Surface.Acceleration,1.0);
            Surface.MaxSpeed = FMath::Max(Surface.MaxSpeed,1.0);
            Surface.Coast = FMath::Min(Surface.Coast,1.0);
        }
        return Surface;
    }
    inline FArcadeDriveTuning ComposeDriveTuning(const FArcadeDriveTuning& Base,
        const FWorldDriveProfile& Surface, const FVehicleUpgrades& Upgrades)
    {
        auto Result = Base;
        const double Engine = UpgradeMultiplier(Upgrades,EUpgradeCategory::Engine);
        Result.MaxSpeed *= Surface.MaxSpeed * Engine;
        Result.ReverseSpeed *= Surface.MaxSpeed;
        Result.Acceleration *= Surface.Acceleration * Engine;
        Result.Brake *= Surface.Brake;
        Result.Coast *= Surface.Coast;
        Result.Grip *= Surface.Grip * UpgradeMultiplier(Upgrades,EUpgradeCategory::Traction);
        return Result;
    }
}
