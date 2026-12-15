#pragma once
#include "VehicleDamageRules.h"

namespace RagingRacer
{
    // Shared planar geometry for the fictional greybox combat consumers.
    inline constexpr double MicroProjectileSpeed=4000.0;
    inline constexpr double MicroProjectileDamage=35.0;
    inline constexpr double MicroProjectileRadius=18.0;
    inline constexpr double DefaultProjectileLifetime=2.0;
    inline constexpr double HazardLifetime=12.0;
    inline constexpr double HazardArmSeconds=.25;
    inline constexpr double CaltropRadius=170.0;
    inline constexpr double CaltropDamage=25.0;
    inline constexpr double RearHazardOffset=240.0;
    inline double GuidedProjectileYaw(double Yaw,const FVector& Delta,double Seconds)
    {
        const double Desired=FMath::RadiansToDegrees(FMath::Atan2(Delta.Y,Delta.X));
        const double Error=FMath::FindDeltaAngleDegrees(Yaw,Desired);
        return Yaw+FMath::Clamp(Error,-180.0*Seconds,180.0*Seconds);
    }
    inline EHitDirection ClassifyImpact(double Alignment)
    {
        return Alignment>.5?EHitDirection::Front:Alignment<-.5?EHitDirection::Rear:EHitDirection::Side;
    }
    inline bool HazardInRange(const FVector& Delta,double Radius)
    {
        return !Delta.ContainsNaN() && FMath::IsFinite(Radius) && Radius>0 &&
            FMath::Abs(Delta.Z)<=160 && Delta.SizeSquared2D()<=FMath::Square(Radius);
    }
}
