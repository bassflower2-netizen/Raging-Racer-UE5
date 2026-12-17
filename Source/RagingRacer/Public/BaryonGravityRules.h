#pragma once
#include "WorldDriveTuning.h"
namespace RagingRacer
{
    // Arcade approximation: gravity modifies traction and longitudinal response.
    // No global engine gravity mutation; the pawn's swept deck height is unchanged.
    inline bool ResolveGravitySurfaceScale(double Gravity,double Exposure,bool bAnchor,double& Out)
    {
        Out=1.;
        if(!FMath::IsFinite(Gravity)||Gravity<0.25||Gravity>3||
            !FMath::IsFinite(Exposure)||Exposure<0||Exposure>2)return false;
        Out=FMath::Clamp(1.+(Gravity-1.)*Exposure*(bAnchor?0.:1.),0.25,4.);
        return true;
    }
    // Resource policy uses the exact same effective gravity as driving.
    // Neutral or invalid fields cannot justify consuming an anchor.
    inline bool ShouldUseRivalGravityAnchor(double EffectiveGravity,double Exposure)
    {
        double Scale=1.;
        return ResolveGravitySurfaceScale(EffectiveGravity,Exposure,false,Scale) &&
            !FMath::IsNearlyEqual(Scale,1.);
    }
    inline FWorldDriveProfile ApplyGravitySurface(FWorldDriveProfile Surface,double Gravity,bool bAnchor=false)
    {
        double SafeG=1.;
        if(!ResolveGravitySurfaceScale(Gravity,Surface.GravityExposure,bAnchor,SafeG))return Surface;
        Surface.Grip*=FMath::Sqrt(SafeG);
        Surface.Brake*=FMath::Sqrt(SafeG);
        Surface.Acceleration/=FMath::Sqrt(SafeG);
        Surface.MaxSpeed/=FMath::Pow(SafeG,0.25);
        Surface.Coast*=FMath::Sqrt(SafeG);
        return Surface;
    }
}
