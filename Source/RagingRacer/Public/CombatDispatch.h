#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    enum class EProjectileProfile : uint8 { Micro, Mire, Salvo, Rotary, RearNail, Acid, Heavy, Rapid, Vacuum };
    enum class EHazardProfile : uint8 { Caltrops, Freeze, Oil, Proximity, EMP, Acid, Gravity, Spore, Drift, Adhesion, FireOil };
    // Beam chassis use their own immediate trace consumers; every other
    // front weapon has a canonical projectile family.
    inline bool ResolveForwardProjectile(const FString& Vehicle,EProjectileProfile& Out)
    {
        if(Vehicle==TEXT("V01"))Out=EProjectileProfile::Micro;
        else if(Vehicle==TEXT("V03"))Out=EProjectileProfile::Mire;
        else if(Vehicle==TEXT("V04"))Out=EProjectileProfile::Salvo;
        else if(Vehicle==TEXT("V06"))Out=EProjectileProfile::Rotary;
        else if(Vehicle==TEXT("V07"))Out=EProjectileProfile::Acid;
        else if(Vehicle==TEXT("V08"))Out=EProjectileProfile::Heavy;
        else if(Vehicle==TEXT("V10"))Out=EProjectileProfile::Rapid;
        else if(Vehicle==TEXT("V11"))Out=EProjectileProfile::Vacuum;
        else return false;
        return true;
    }
    inline bool AllowsProjectileGuidance(EProjectileProfile Profile)
    {
        return Profile==EProjectileProfile::Micro||Profile==EProjectileProfile::Heavy;
    }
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
