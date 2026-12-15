#pragma once
#include "WorldDriveTuning.h"
namespace RagingRacer
{
    // Arcade approximation: gravity modifies traction and longitudinal response.
    // No global engine gravity mutation; the pawn's swept deck height is unchanged.
    inline FWorldDriveProfile ApplyGravitySurface(FWorldDriveProfile Surface,double Gravity,bool bAnchor=false)
    {
        if (!FMath::IsFinite(Gravity) || Gravity<0.25 || Gravity>3 ||
            !FMath::IsFinite(Surface.GravityExposure) || Surface.GravityExposure<0 || Surface.GravityExposure>2)
            return Surface;
        const double G=1+(Gravity-1)*Surface.GravityExposure*(bAnchor?0.0:1.0);
        const double SafeG=FMath::Clamp(G,0.25,4.0);
        Surface.Grip*=FMath::Sqrt(SafeG);
        Surface.Brake*=FMath::Sqrt(SafeG);
        Surface.Acceleration/=FMath::Sqrt(SafeG);
        Surface.MaxSpeed/=FMath::Pow(SafeG,0.25);
        Surface.Coast*=FMath::Sqrt(SafeG);
        return Surface;
    }
}
