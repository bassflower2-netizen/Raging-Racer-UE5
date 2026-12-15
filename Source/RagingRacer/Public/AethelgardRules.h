#pragma once
#include "WorldDriveTuning.h"
namespace RagingRacer
{
    inline FWorldDriveProfile ApplyUrbanSurface(FWorldDriveProfile Surface,int32 Zone)
    {
        if (Zone==1)
        {
            Surface.Grip*=1.1;
            Surface.Coast*=.9;
        }
        else if (Zone==2)
        {
            const double E=FMath::Clamp(Surface.UrbanExposure,0.0,1.0);
            Surface.Grip*=1-.4*E;
            Surface.Brake*=1-.3*E;
            Surface.Acceleration*=1-.15*E;
        }
        return Surface;
    }
}
