#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    inline constexpr double RivalAudioRange=3500.;
    inline constexpr int32 RaceOneShotLimit=4;
    // Planar distance from local racer, independent of overhead camera height.
    inline double RivalAudioGain(double Distance,bool Visible)
    {
        if(!Visible||!FMath::IsFinite(Distance)||Distance<0||Distance>=RivalAudioRange)return 0;
        const double T=FMath::Clamp((Distance-300.)/(RivalAudioRange-300.),0.,1.);
        return FMath::Square(1-T);
    }
}
