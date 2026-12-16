#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    struct FFinishCameraFrame
    {
        FVector Offset=FVector::ZeroVector;
        double FieldOfView=90;
    };
    // A restrained overhead pullback from the last driving camera pose.
    // Pure presentation, no rotation, track traversal or simulated replay.
    inline bool ReadFinishCameraFrame(const FVector& StartOffset,double StartFov,double Age,FFinishCameraFrame& Out)
    {
        if(StartOffset.ContainsNaN()||!FMath::IsFinite(StartFov)||StartFov<60||StartFov>110||
            !FMath::IsFinite(Age)||Age<0||StartOffset.Z<1000||StartOffset.Z>3000||
            StartOffset.Size2D()>600)return false;
        const double T=FMath::Clamp(Age/2.5,0.,1.);
        const double Blend=T*T*(3.-2.*T);
        const FVector Target=FVector(0,0,StartOffset.Z+650.);
        Out.Offset=FMath::Lerp(StartOffset,Target,Blend);
        Out.FieldOfView=FMath::Lerp(StartFov,88.,Blend);
        return true;
    }
    // Camera-only state, independent of collision and driving rules.
    class FPrototypeCameraState
    {
        FVector LookAhead=FVector::ZeroVector;
        double Lift=0,FieldOfView=90,Impact=0;
    public:
        void Reset(){LookAhead=FVector::ZeroVector;Lift=0;FieldOfView=90;Impact=0;}
        void Advance(const FVector& Velocity,double Seconds,double Brake=0)
        {
            if(Velocity.ContainsNaN()||!FMath::IsFinite(Seconds)||Seconds<=0||Seconds>.05||!FMath::IsFinite(Brake))return;
            const double Speed=Velocity.Size2D();
            if(!FMath::IsFinite(Speed))return;
            const double Ratio=FMath::Clamp(Speed/2500.0,0.0,1.0);
            const double Braking=FMath::Clamp(Brake,0.,1.);
            const FVector Target=Velocity.GetSafeNormal2D()*(450.0*Ratio*(1.-.25*Braking));
            const double Blend=1.0-FMath::Exp(-5.0*Seconds);
            LookAhead=FMath::Lerp(LookAhead,Target,Blend);
            Lift=FMath::Lerp(Lift,600.0*Ratio,Blend);
            FieldOfView=FMath::Lerp(FieldOfView,90.+6.*Ratio,Blend);
            Impact=FMath::Max(0.,Impact-Seconds*3.);
        }
        // A short, bounded HUD accent; no camera shake or driving impulse.
        void NotifyImpact(double DamageFraction)
        {
            if(!FMath::IsFinite(DamageFraction)||DamageFraction<=0)return;
            Impact=FMath::Max(Impact,FMath::Clamp(DamageFraction*3.,.15,1.));
        }
        double GetFieldOfView() const{return FieldOfView;}
        double GetImpact() const{return Impact;

        }
        FVector GetOffset(bool bHeading) const
        {
            return LookAhead+FVector(0,0,(bHeading?1800.0:1400.0)+Lift);
        }
    };
}
