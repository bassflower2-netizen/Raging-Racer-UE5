#pragma once
#include "WorldDriveTuning.h"
namespace RagingRacer
{
    inline FWorldDriveProfile ApplyLunarSurface(FWorldDriveProfile Surface,double Gravity)
    {
        if (!FMath::IsFinite(Gravity) || Gravity<0 || Gravity>=1) return Surface;
        const double Loss=(1-Gravity)*FMath::Clamp(Surface.LunarExposure,0.0,1.0);
        Surface.Grip*=1-.65*Loss;
        Surface.Brake*=1-.45*Loss;
        Surface.Acceleration*=1-.25*Loss;
        Surface.Coast*=1-.5*Loss;
        return Surface;
    }
}
