#pragma once
#include "CoreMinimal.h"
#include "ArcadeDriveState.h"
namespace RagingRacer
{
    // Exact approved percentages from pinned Godot drivers.json; no balancing edits.
    struct FDriverProfile
    {
        const TCHAR* Id;
        const TCHAR* SignatureVehicle;
        const TCHAR* HomeWorld;
        int32 Acceleration,TopSpeed,Handling,Offense,WeaponStrength,Defense;
    };
    inline constexpr FDriverProfile DriverProfiles[]={
        {TEXT("D01"),TEXT("V01"),TEXT("P01"),15,10,20,15,10,-5},
        {TEXT("D02"),TEXT("V02"),TEXT("P02"),5,5,25,10,15,10},
        {TEXT("D03"),TEXT("V03"),TEXT("P03"),-5,-10,20,10,15,25},
        {TEXT("D04"),TEXT("V04"),TEXT("P04"),0,5,10,20,20,20},
        {TEXT("D05"),TEXT("V05"),TEXT("P05"),20,15,20,10,10,0},
        {TEXT("D06"),TEXT("V06"),TEXT("P06"),15,25,15,15,10,5},
        {TEXT("D07"),TEXT("V07"),TEXT("P07"),5,0,10,20,25,10},
        {TEXT("D08"),TEXT("V08"),TEXT("P08"),-10,-10,15,15,20,30},
        {TEXT("D09"),TEXT("V09"),TEXT("P09"),15,5,25,15,10,5},
        {TEXT("D10"),TEXT("V10"),TEXT("P10"),15,15,20,20,15,5},
        {TEXT("D11"),TEXT("V11"),TEXT("P11"),10,20,20,15,15,10},
        {TEXT("D12"),TEXT("V12"),TEXT("P12"),15,15,20,15,10,15}
    };
    inline const FDriverProfile* FindDriver(const FString& Id)
    {
        for(const auto& P:DriverProfiles) if(Id==P.Id) return &P;
        return nullptr;
    }
    inline double DriverMultiplier(int32 Percent) {return 1.0+Percent/100.0;}
    inline FArcadeDriveTuning ApplyDriverDrive(FArcadeDriveTuning T,const FDriverProfile* P)
    {
        if(!P) return T;
        T.Acceleration*=DriverMultiplier(P->Acceleration);
        T.MaxSpeed*=DriverMultiplier(P->TopSpeed);
        T.Grip*=DriverMultiplier(P->Handling);
        return T;
    }
    inline double DriverWeaponMultiplier(const FDriverProfile* P)
    {
        return P?DriverMultiplier(P->WeaponStrength):1.0;
    }
    inline double DriverDefenseMultiplier(const FDriverProfile* P)
    {
        return P?DriverMultiplier(P->Defense):1.0;
    }
    // Weapon cadence shared by player and AI; self-action cooldowns unchanged.
    inline double DriverHealthCapacity(double Base,const FDriverProfile* P)
    {
        return FMath::RoundToDouble(Base*DriverDefenseMultiplier(P));
    }
    inline FString NextDriverId(const FString& Current)
    {
        for(int32 I=0;I<12;++I) if(Current==DriverProfiles[I].Id) return DriverProfiles[(I+1)%12].Id;
        return DriverProfiles[0].Id;
    }
    inline double DriverCombatInterval(const FDriverProfile* P,double Base)
    {
        return P?Base/DriverMultiplier(P->Offense):Base;
    }
}
