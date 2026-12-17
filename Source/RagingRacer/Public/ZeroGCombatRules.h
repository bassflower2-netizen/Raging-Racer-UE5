#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    inline constexpr double VacuumPlasmaDamage=32;
    inline constexpr double VacuumPlasmaSpeed=4800;
    inline constexpr double MagneticAdhesionDamage=12;
    inline constexpr double MagneticAdhesionDuration=2.5;
    inline bool CanLunarLaunch(double Gravity,double Speed,bool bAlreadyLaunched)
    {
        return !bAlreadyLaunched && FMath::IsFinite(Gravity) && Gravity>=0 && Gravity<=.16 &&
            FMath::IsFinite(Speed) && Speed>700;
    }
    class FAdhesionStatus
    {
        double Remaining=0;
    public:
        double GetRemaining() const { return Remaining > UE_SMALL_NUMBER ? Remaining : 0.0; }
        void Clear(){Remaining=0;}
        bool IsActive() const{return Remaining>UE_SMALL_NUMBER;}
        void Apply(double Seconds){if(FMath::IsFinite(Seconds)&&Seconds>0) Remaining=FMath::Max(Remaining,FMath::Min(Seconds,3.0));}
        void Advance(double Seconds){if(FMath::IsFinite(Seconds)&&Seconds>0) Remaining=FMath::Max(0.0,Remaining-Seconds);}
        double SpeedMultiplier() const{return IsActive()?.6:1;}
    };
}
