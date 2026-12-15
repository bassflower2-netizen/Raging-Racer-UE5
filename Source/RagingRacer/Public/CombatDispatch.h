#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    enum class EProjectileProfile : uint8 { Micro, Mire, Salvo, Rotary, RearNail, Acid, Heavy, Rapid, Vacuum };
    enum class EHazardProfile : uint8 { Caltrops, Freeze, Oil, Proximity, EMP, Acid, Gravity, Spore, Drift, Adhesion, FireOil };
    inline bool ResolveRearHazard(const FString& Vehicle, EHazardProfile& Out)
    {
        if (Vehicle.Len()!=3 || Vehicle[0]!=TEXT('V') || Vehicle[1]<TEXT('0') || Vehicle[1]>TEXT('9') || Vehicle[2]<TEXT('0') || Vehicle[2]>TEXT('9')) return false;
        const int32 Index=(Vehicle[1]-TEXT('0'))*10+Vehicle[2]-TEXT('0');
        switch(Index)
        {
            case 1: Out=EHazardProfile::Caltrops; break;
            case 2: Out=EHazardProfile::Freeze; break;
            case 3: Out=EHazardProfile::Oil; break;
            case 4: Out=EHazardProfile::Proximity; break;
            case 5: Out=EHazardProfile::EMP; break;
            case 7: Out=EHazardProfile::Acid; break;
            case 8: Out=EHazardProfile::Gravity; break;
            case 9: Out=EHazardProfile::Spore; break;
            case 10: Out=EHazardProfile::Drift; break;
            case 11: Out=EHazardProfile::Adhesion; break;
            case 12: Out=EHazardProfile::FireOil; break;
            default: return false;
        }
        return true;
    }
}
