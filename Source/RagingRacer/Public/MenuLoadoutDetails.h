#pragma once
#include "DriverCatalog.h"
#include "VehicleActionState.h"
#include "VehicleEffectCatalog.h"
namespace RagingRacer
{
    struct FDriverAttributeBar
    {
        int32 Percent=0;
        double Start=.5,Width=0;
    };
    inline FDriverAttributeBar MakeDriverAttributeBar(int32 Percent)
    {
        const double Signed=FMath::Clamp(Percent,-30,30)/60.;
        return {Percent,.5+FMath::Min(0.,Signed),FMath::Abs(Signed)};
    }
    inline bool DriverAttributeAt(const FDriverProfile& P,int32 Index,FDriverAttributeBar& Out)
    {
        const int32 V[]={P.Acceleration,P.TopSpeed,P.Handling,P.Offense,P.WeaponStrength,P.Defense};
        if(Index<0||Index>=6)return false;
        Out=MakeDriverAttributeBar(V[Index]);return true;
    }
    struct FMenuActionDetail
    {
        const TCHAR* Name=nullptr;
        const TCHAR* Button=nullptr;
        int32 BaseCapacity=0;
        double BaseCooldown=0,EffectDuration=0;
    };
    inline bool ResolveMenuActionDetail(const FString& Vehicle,EActionSlot Slot,FMenuActionDetail& Out)
    {
        const auto* Loadout=FindLoadout(Vehicle);
        const auto* Effect=FindEffect(Vehicle,Slot);
        if(!Loadout||!Effect)return false;
        const int32 I=static_cast<int32>(Slot);
        const TCHAR* Buttons[]={TEXT("X"),TEXT("B"),TEXT("Y"),TEXT("A")};
        Out={ActionId(*Loadout,Slot),Buttons[I],DefaultActionConfigs[I].Capacity,
            DefaultActionConfigs[I].CooldownSeconds,Effect->DurationSeconds};
        return true;
    }
}
