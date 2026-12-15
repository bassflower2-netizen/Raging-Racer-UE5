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
        double HeatExposure = 1;
        double WindExposure = 1;
        double CorrosionExposure = 1;
        double GravityExposure = 1;
        double SporeExposure = 1;
        double GravelExposure = 1;
        double LunarExposure = 1;
        double UrbanExposure = 1;
    };
    inline bool ResolveWorldDrive(const FString& World, const FString& Vehicle, FWorldDriveProfile& Out)
    {
        if (Vehicle != TEXT("V01") && Vehicle != TEXT("V02") && Vehicle != TEXT("V03") && Vehicle != TEXT("V04") && Vehicle != TEXT("V05") && Vehicle != TEXT("V06") && Vehicle != TEXT("V07") && Vehicle != TEXT("V08") && Vehicle != TEXT("V09") && Vehicle != TEXT("V10") && Vehicle != TEXT("V11") && Vehicle != TEXT("V12")) return false;
        if (World == TEXT("P01"))
        {
            if (Vehicle == TEXT("V12")) { Out = {0.88,0.9,0.9,1.05,0.95,false}; return true; }
            if (Vehicle == TEXT("V11")) { Out = {0.8,0.8,0.85,1.1,0.9,false}; return true; }
            if (Vehicle == TEXT("V10")) { Out = {0.9,0.9,0.9,1.05,0.95,false}; return true; }
            if (Vehicle == TEXT("V09")) { Out = {0.88,0.85,0.9,1.05,0.9,false}; return true; }
            if (Vehicle == TEXT("V08")) { Out = {0.85,0.9,0.7,1.2,0.8,false}; return true; }
            if (Vehicle == TEXT("V07")) { Out = {0.85,0.85,0.85,1.1,0.9,false}; return true; }
            if (Vehicle == TEXT("V06")) { Out = {0.9,0.8,0.9,0.95,0.95,false}; return true; }
            if (Vehicle == TEXT("V05")) { Out = {0.68,0.8,0.85,1.15,0.85,false}; return true; }
            if (Vehicle == TEXT("V04")) { Out = {0.82,0.9,0.8,1.1,0.85,false}; return true; }
            if (Vehicle == TEXT("V03")) { Out = {0.80,0.90,0.80,1.1,0.85,false}; return true; }
            Out = Vehicle == TEXT("V01") ? FWorldDriveProfile{} : FWorldDriveProfile{0.85,0.9,0.9,1.0};
            return true;
        }
        if (World == TEXT("P02"))
        {
            if (Vehicle == TEXT("V12")) { Out = {0.55,0.7,0.8,0.85,0.85,false}; return true; }
            if (Vehicle == TEXT("V11")) { Out = {0.55,0.7,0.8,0.85,0.85,false}; return true; }
            if (Vehicle == TEXT("V10")) { Out = {0.55,0.7,0.8,0.85,0.85,false}; return true; }
            if (Vehicle == TEXT("V09")) { Out = {0.55,0.7,0.8,0.85,0.85,false}; return true; }
            if (Vehicle == TEXT("V08")) { Out = {0.55,0.7,0.65,0.85,0.75,false}; return true; }
            if (Vehicle == TEXT("V07")) { Out = {0.5,0.7,0.8,0.85,0.85,false}; return true; }
            if (Vehicle == TEXT("V06")) { Out = {0.65,0.7,0.85,0.8,0.9,false}; return true; }
            if (Vehicle == TEXT("V05")) { Out = {0.40,0.65,0.75,0.8,0.8,false}; return true; }
            if (Vehicle == TEXT("V04")) { Out = {0.42,0.6,0.7,0.8,0.8,false}; return true; }
            if (Vehicle == TEXT("V03")) { Out = {0.45,0.65,0.70,0.8,0.80,false}; return true; }
            Out = Vehicle == TEXT("V02") ? FWorldDriveProfile{0.80,0.85,0.95,0.8} :
                FWorldDriveProfile{0.35,0.55,0.75,0.6};
            return true;
        }
        if (World == TEXT("P03"))
        {
            if (Vehicle == TEXT("V12")) Out = {0.65,0.75,0.7,1.4,0.75,true};
            else if (Vehicle == TEXT("V11")) Out = {0.65,0.75,0.7,1.4,0.75,true};
            else if (Vehicle == TEXT("V10")) Out = {0.8,0.85,0.8,1.2,0.85,true};
            else if (Vehicle == TEXT("V09")) Out = {0.85,0.85,0.85,1.15,0.9,true};
            else if (Vehicle == TEXT("V08")) Out = {0.7,0.8,0.65,1.45,0.7,true};
            else if (Vehicle == TEXT("V07")) Out = {0.8,0.85,0.8,1.2,0.85,true};
            else if (Vehicle == TEXT("V06")) Out = {0.75,0.8,0.85,1.05,0.9,true};
            else if (Vehicle == TEXT("V05")) Out = {0.55,0.75,0.7,1.4,0.75,true};
            else if (Vehicle == TEXT("V04")) Out = {0.65,0.8,0.7,1.4,0.75,true};
            else if (Vehicle == TEXT("V03")) Out = {0.90,0.90,0.85,1.15,0.90,true};
            else if (Vehicle == TEXT("V01")) Out = {0.50,0.75,0.55,1.7,0.65,true};
            else Out = {0.40,0.70,0.50,1.8,0.60,true};
            return true;
        }
        if (World == TEXT("P04"))
        {
            if (Vehicle == TEXT("V12")) Out = {0.75,0.85,0.8,1.15,0.85,false,0.8};
            else if (Vehicle == TEXT("V11")) Out = {0.7,0.8,0.8,1.2,0.85,false,0.8};
            else if (Vehicle == TEXT("V10")) Out = {0.75,0.8,0.8,1.15,0.85,false,0.9};
            else if (Vehicle == TEXT("V09")) Out = {0.65,0.75,0.8,1.2,0.85,false,1.1};
            else if (Vehicle == TEXT("V08")) Out = {0.8,0.85,0.7,1.2,0.8,false,0.7};
            else if (Vehicle == TEXT("V07")) Out = {0.7,0.8,0.8,1.15,0.85,false,0.8};
            else if (Vehicle == TEXT("V06")) Out = {0.7,0.8,0.8,1.1,0.85,false,1.0};
            else if (Vehicle == TEXT("V05")) Out = {0.55,0.7,0.75,1.3,0.75,false,1.1};
            else if (Vehicle == TEXT("V04")) Out = {0.92,0.95,0.9,1.05,0.95,false,0.25};
            else if (Vehicle == TEXT("V01")) Out = {0.75,0.85,0.8,1.2,0.85,false,0.65};
            else if (Vehicle == TEXT("V02")) Out = {0.45,0.65,0.65,1.4,0.7,false,1.2};
            else Out = {0.65,0.8,0.7,1.3,0.8,false,0.9};
            return true;
        }
        if (World == TEXT("P05"))
        {
            if (Vehicle == TEXT("V12")) Out = {0.7,0.8,0.75,1.2,0.8,false};
            else if (Vehicle == TEXT("V11")) Out = {0.7,0.8,0.75,1.2,0.8,false};
            else if (Vehicle == TEXT("V10")) Out = {0.7,0.8,0.75,1.2,0.8,false};
            else if (Vehicle == TEXT("V09")) Out = {0.75,0.8,0.8,1.2,0.85,false};
            else if (Vehicle == TEXT("V08")) Out = {0.65,0.8,0.65,1.4,0.7,false};
            else if (Vehicle == TEXT("V07")) Out = {0.8,0.85,0.8,1.15,0.85,false};
            else if (Vehicle == TEXT("V06")) Out = {0.8,0.8,0.85,1.1,0.9,false};
            else if (Vehicle == TEXT("V05")) Out = {0.92,0.95,0.95,1.05,0.95,false};
            else if (Vehicle == TEXT("V01")) Out = {0.72,0.8,0.85,1.15,0.9,false};
            else if (Vehicle == TEXT("V02")) Out = {0.68,0.75,0.8,1.2,0.85,false};
            else if (Vehicle == TEXT("V03")) Out = {0.78,0.85,0.8,1.15,0.85,false};
            else Out = {0.7,0.8,0.75,1.25,0.8,false};
            return true;
        }
        if (World == TEXT("P06"))
        {
            if (Vehicle == TEXT("V12")) Out = {0.8,0.85,0.85,1.1,0.9,false,1,0.75};
            else if (Vehicle == TEXT("V11")) Out = {0.9,0.85,0.9,1.0,0.95,false,1,0.5};
            else if (Vehicle == TEXT("V10")) Out = {0.8,0.85,0.85,1.1,0.9,false,1,0.8};
            else if (Vehicle == TEXT("V09")) Out = {0.8,0.8,0.85,1.1,0.9,false,1,0.9};
            else if (Vehicle == TEXT("V08")) Out = {0.85,0.85,0.7,1.2,0.8,false,1,0.4};
            else if (Vehicle == TEXT("V07")) Out = {0.78,0.85,0.85,1.1,0.9,false,1,0.75};
            else if (Vehicle == TEXT("V06")) Out = {0.95,0.9,0.95,0.95,1.0,false,1,0.25};
            else if (Vehicle == TEXT("V01")) Out = {0.75,0.8,0.85,1.1,0.9,false,1,1.0};
            else if (Vehicle == TEXT("V02")) Out = {0.7,0.8,0.8,1.1,0.85,false,1,0.8};
            else if (Vehicle == TEXT("V03")) Out = {0.8,0.85,0.8,1.2,0.8,false,1,0.65};
            else if (Vehicle == TEXT("V04")) Out = {0.8,0.85,0.75,1.2,0.8,false,1,0.55};
            else Out = {0.72,0.8,0.85,1.1,0.9,false,1,1.15};
            return true;
        }
        if (World == TEXT("P07"))
        {
            if (Vehicle == TEXT("V12")) Out = {0.8,0.85,0.85,1.1,0.9,false,1,1,0.8};
            else if (Vehicle == TEXT("V11")) Out = {0.75,0.8,0.8,1.15,0.85,false,1,1,0.8};
            else if (Vehicle == TEXT("V10")) Out = {0.75,0.8,0.8,1.15,0.85,false,1,1,0.85};
            else if (Vehicle == TEXT("V09")) Out = {0.8,0.85,0.85,1.1,0.9,false,1,1,0.8};
            else if (Vehicle == TEXT("V08")) Out = {0.8,0.85,0.7,1.2,0.8,false,1,1,0.65};
            else if (Vehicle == TEXT("V07")) Out = {0.95,0.95,0.95,1.05,0.95,false,1,1,0.20};
            else if (Vehicle == TEXT("V01")) Out = {0.7,0.8,0.8,1.2,0.85,false,1,1,1.0};
            else if (Vehicle == TEXT("V02")) Out = {0.65,0.75,0.75,1.2,0.8,false,1,1,1.1};
            else if (Vehicle == TEXT("V03")) Out = {0.8,0.85,0.85,1.15,0.85,false,1,1,0.75};
            else if (Vehicle == TEXT("V04")) Out = {0.75,0.85,0.8,1.2,0.8,false,1,1,0.65};
            else if (Vehicle == TEXT("V05")) Out = {0.72,0.8,0.8,1.15,0.85,false,1,1,0.85};
            else Out = {0.85,0.8,0.9,1.0,0.9,false,1,1,0.9};
            return true;
        }
        if (World == TEXT("P08"))
        {
            if (Vehicle == TEXT("V12")) Out = {0.85,0.85,0.85,1.1,0.9,false,1,1,1,0.8};
            else if (Vehicle == TEXT("V11")) Out = {0.85,0.85,0.85,1.1,0.9,false,1,1,1,0.5};
            else if (Vehicle == TEXT("V10")) Out = {0.8,0.85,0.8,1.1,0.85,false,1,1,1,0.85};
            else if (Vehicle == TEXT("V09")) Out = {0.8,0.8,0.85,1.1,0.9,false,1,1,1,0.9};
            else if (Vehicle == TEXT("V08")) Out = {0.95,0.95,0.9,1.1,0.95,false,1,1,1,0.2};
            else if (Vehicle == TEXT("V01")) Out = {0.8,0.85,0.85,1.1,0.9,false,1,1,1,1.0};
            else if (Vehicle == TEXT("V02")) Out = {0.75,0.8,0.8,1.1,0.85,false,1,1,1,0.9};
            else if (Vehicle == TEXT("V03")) Out = {0.8,0.85,0.8,1.2,0.85,false,1,1,1,0.8};
            else if (Vehicle == TEXT("V04")) Out = {0.85,0.9,0.75,1.2,0.8,false,1,1,1,0.7};
            else if (Vehicle == TEXT("V05")) Out = {0.7,0.8,0.8,1.1,0.9,false,1,1,1,1.15};
            else if (Vehicle == TEXT("V06")) Out = {0.8,0.8,0.85,1.0,0.9,false,1,1,1,0.85};
            else Out = {0.8,0.85,0.8,1.1,0.85,false,1,1,1,0.95};
            return true;
        }
        if (World == TEXT("P09"))
        {
            if (Vehicle == TEXT("V12")) Out = {0.8,0.85,0.85,1.1,0.9,false,1,1,1,1,0.8};
            else if (Vehicle == TEXT("V11")) Out = {0.75,0.8,0.8,1.2,0.85,false,1,1,1,1,0.85};
            else if (Vehicle == TEXT("V10")) Out = {0.85,0.85,0.85,1.1,0.9,false,1,1,1,1,0.75};
            else if (Vehicle == TEXT("V09")) Out = {0.95,0.95,0.95,1.05,0.95,false,1,1,1,1,0.2};
            else if (Vehicle == TEXT("V01")) Out = {0.75,0.8,0.85,1.15,0.9,false,1,1,1,1,1};
            else if (Vehicle == TEXT("V02")) Out = {0.65,0.75,0.8,1.2,0.85,false,1,1,1,1,1.1};
            else if (Vehicle == TEXT("V03")) Out = {0.85,0.85,0.8,1.1,0.85,false,1,1,1,1,0.7};
            else if (Vehicle == TEXT("V04")) Out = {0.75,0.85,0.75,1.2,0.8,false,1,1,1,1,0.85};
            else if (Vehicle == TEXT("V05")) Out = {0.78,0.85,0.85,1.15,0.9,false,1,1,1,1,0.9};
            else if (Vehicle == TEXT("V06")) Out = {0.85,0.8,0.9,1.0,0.9,false,1,1,1,1,0.95};
            else if (Vehicle == TEXT("V07")) Out = {0.8,0.85,0.85,1.1,0.9,false,1,1,1,1,0.6};
            else Out = {0.75,0.85,0.75,1.2,0.8,false,1,1,1,1,0.8};
            return true;
        }
        if (World == TEXT("P10"))
        {
            if (Vehicle == TEXT("V12")) Out = {0.85,0.9,0.85,1.1,0.9,false,1,1,1,1,1,0.7};
            else if (Vehicle == TEXT("V11")) Out = {0.85,0.85,0.85,1.1,0.9,false,1,1,1,1,1,0.65};
            else if (Vehicle == TEXT("V10")) Out = {0.95,0.95,0.95,1.0,0.95,false,1,1,1,1,1,0.2};
            else if (Vehicle == TEXT("V01")) Out = {0.85,0.85,0.85,1.1,0.9,false};
            else if (Vehicle == TEXT("V02")) Out = {0.65,0.75,0.8,1.2,0.8,false};
            else if (Vehicle == TEXT("V03")) Out = {0.85,0.9,0.8,1.15,0.85,false,1,1,1,1,1,0.6};
            else if (Vehicle == TEXT("V04")) Out = {0.75,0.85,0.8,1.15,0.85,false};
            else if (Vehicle == TEXT("V05")) Out = {0.7,0.8,0.8,1.2,0.85,false};
            else if (Vehicle == TEXT("V06")) Out = {0.85,0.8,0.9,1.0,0.9,false,1,1,1,1,1,0.5};
            else if (Vehicle == TEXT("V07")) Out = {0.8,0.85,0.85,1.1,0.9,false};
            else if (Vehicle == TEXT("V08")) Out = {0.8,0.85,0.75,1.2,0.8,false,1,1,1,1,1,0.8};
            else Out = {0.85,0.85,0.85,1.1,0.9,false,1,1,1,1,1,0.75};
            return true;
        }
        if (World == TEXT("P11"))
        {
            if (Vehicle == TEXT("V12")) Out = {0.85,0.85,0.85,1.1,0.9,false,1,1,1,1,1,1,0.8};
            else if (Vehicle == TEXT("V11")) Out = {0.95,0.95,0.95,1.0,0.95,false,1,1,1,1,1,1,0.15};
            else if (Vehicle == TEXT("V01")) Out = {0.8,0.85,0.85,1.1,0.9,false};
            else if (Vehicle == TEXT("V02")) Out = {0.7,0.8,0.8,1.1,0.85,false};
            else if (Vehicle == TEXT("V03")) Out = {0.75,0.85,0.75,1.2,0.8,false};
            else if (Vehicle == TEXT("V04")) Out = {0.75,0.85,0.8,1.15,0.85,false};
            else if (Vehicle == TEXT("V05")) Out = {0.7,0.8,0.8,1.1,0.85,false};
            else if (Vehicle == TEXT("V06")) Out = {0.9,0.85,0.9,1.0,0.95,false,1,1,1,1,1,1,0.55};
            else if (Vehicle == TEXT("V07")) Out = {0.8,0.85,0.85,1.1,0.9,false};
            else if (Vehicle == TEXT("V08")) Out = {0.85,0.85,0.8,1.1,0.85,false,1,1,1,1,1,1,0.4};
            else if (Vehicle == TEXT("V09")) Out = {0.8,0.85,0.85,1.1,0.9,false};
            else Out = {0.85,0.85,0.9,1.05,0.9,false,1,1,1,1,1,1,0.7};
            return true;
        }
        if (World == TEXT("P12"))
        {
            if (Vehicle == TEXT("V12")) Out = {1.0,1.0,1.0,1.0,1.0,false,1,1,1,1,1,1,1,0.2};
            else if (Vehicle == TEXT("V01")) Out = {0.85,0.85,0.85,1.1,0.9,false};
            else if (Vehicle == TEXT("V02")) Out = {0.8,0.85,0.85,1.1,0.9,false};
            else if (Vehicle == TEXT("V03")) Out = {0.75,0.85,0.75,1.2,0.8,false};
            else if (Vehicle == TEXT("V04")) Out = {0.8,0.85,0.8,1.15,0.85,false};
            else if (Vehicle == TEXT("V05")) Out = {0.75,0.8,0.8,1.1,0.85,false};
            else if (Vehicle == TEXT("V06")) Out = {0.9,0.85,0.9,1.0,0.95,false,1,1,1,1,1,1,1,0.65};
            else if (Vehicle == TEXT("V07")) Out = {0.85,0.85,0.85,1.1,0.9,false};
            else if (Vehicle == TEXT("V08")) Out = {0.8,0.85,0.75,1.2,0.8,false};
            else if (Vehicle == TEXT("V09")) Out = {0.85,0.85,0.85,1.1,0.9,false};
            else if (Vehicle == TEXT("V10")) Out = {0.9,0.9,0.9,1.05,0.95,false,1,1,1,1,1,1,1,0.6};
            else Out = {0.85,0.85,0.85,1.1,0.9,false,1,1,1,1,1,1,1,0.8};
            return true;
        }
        return false;
    }
    // Local water coefficients compose on a copy; planar arcade model.
    inline FWorldDriveProfile ApplyWaterSurface(FWorldDriveProfile Surface,const FString& Vehicle,int32 Depth)
    {
        if (Depth!=1 && Depth!=2) return Surface;
        const bool Amphibious=Vehicle==TEXT("V05");
        const bool Deep=Depth==2;
        Surface.Grip *= Amphibious ? (Deep?0.85:0.95) : (Deep?0.40:0.70);
        Surface.Brake *= Amphibious ? 0.9 : 0.75;
        Surface.Acceleration *= Amphibious ? (Deep?0.95:1.0) : (Deep?0.45:0.75);
        Surface.MaxSpeed *= Amphibious ? (Deep?1.05:1.0) : (Deep?0.45:0.75);
        Surface.Coast *= Amphibious ? 1.1 : (Deep?2.0:1.4);
        return Surface;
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
