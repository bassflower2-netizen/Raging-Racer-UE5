#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    // Camera-only state, independent of collision and driving rules.
    class FPrototypeCameraState
    {
        FVector LookAhead=FVector::ZeroVector;
        double Lift=0;
    public:
        void Reset(){LookAhead=FVector::ZeroVector;Lift=0;}
        void Advance(const FVector& Velocity,double Seconds)
        {
            if(Velocity.ContainsNaN()||!FMath::IsFinite(Seconds)||Seconds<=0||Seconds>.05)return;
            const double Speed=Velocity.Size2D();
            if(!FMath::IsFinite(Speed))return;
            const double Ratio=FMath::Clamp(Speed/2500.0,0.0,1.0);
            const FVector Target=Velocity.GetSafeNormal2D()*(450.0*Ratio);
            const double Blend=1.0-FMath::Exp(-5.0*Seconds);
            LookAhead=FMath::Lerp(LookAhead,Target,Blend);
            Lift=FMath::Lerp(Lift,600.0*Ratio,Blend);
        }
        FVector GetOffset(bool bHeading) const
        {
            return LookAhead+FVector(0,0,(bHeading?1800.0:1400.0)+Lift);
        }
    };
}
