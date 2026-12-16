#pragma once
#include "WorldDriveTuning.h"
#include "DriverCatalog.h"
namespace RagingRacer
{
    // Static setup values, not a measured lap time or a prediction of local
    // hazards, temporary abilities, damage status or actual attained speed.
    struct FMenuVehiclePerformance
    {
        double SpeedKmh=0,Acceleration=0,Grip=0,Brake=0,WeaponPercent=0,IncomingPercent=0;
    };
    inline bool ReadMenuVehiclePerformance(const FString& World,const FString& Vehicle,
        const FString& Driver,const FVehicleUpgrades& Upgrades,FMenuVehiclePerformance& Out)
    {
        FWorldDriveProfile Surface;
        const auto* Profile=FindDriver(Driver);
        if(!Profile||!ResolveWorldDrive(World,Vehicle,Surface))return false;
        for(int32 I=0;I<4;++I)
            if(Upgrades.GetLevel(static_cast<EUpgradeCategory>(I))>MaxUpgradeLevel)return false;
        const auto Drive=ApplyDriverDrive(ComposeDriveTuning(FArcadeDriveTuning{},Surface,Upgrades),Profile);
        Out={Drive.MaxSpeed*.036,Drive.Acceleration/100.,Drive.Grip,Drive.Brake/100.,
            100.*DriverWeaponMultiplier(Profile)*UpgradeMultiplier(Upgrades,EUpgradeCategory::Offense),
            100./UpgradeMultiplier(Upgrades,EUpgradeCategory::Defense)};
        return true;
    }
    inline bool PreviewNextUpgrade(const FVehicleUpgrades& Current,EUpgradeCategory Category,FVehicleUpgrades& Out)
    {
        const auto Index=static_cast<uint8>(Category);
        if(Index>=4)return false;
        for(int32 I=0;I<4;++I)if(Current.Levels[I]>MaxUpgradeLevel)return false;
        if(Current.Levels[Index]>=MaxUpgradeLevel)return false;
        Out=Current;++Out.Levels[Index];return true;
    }
    inline double MenuPerformanceValue(const FMenuVehiclePerformance& P,int32 Index)
    {
        const double Values[]={P.SpeedKmh,P.Acceleration,P.Grip,P.Brake,P.WeaponPercent,P.IncomingPercent};
        return Index>=0&&Index<6?Values[Index]:0.;
    }
}
