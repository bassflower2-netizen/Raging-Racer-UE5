#pragma once
#include "WorldDriveTuning.h"
namespace RagingRacer
{
    inline FWorldDriveProfile ApplyOrganicSurface(FWorldDriveProfile Surface,int32 Zone)
    {
        if (Zone!=1) return Surface;
        const double E=FMath::Clamp(Surface.SporeExposure,0.0,1.2);
        Surface.Grip*=1-0.35*E;
        Surface.Acceleration*=1-0.20*E;
        Surface.Coast*=1+0.35*E;
        return Surface;
    }
    class FSporeStatus
    {
        double Remaining=0, Strength=0;
    public:
        double GetRemaining() const { return Remaining > UE_SMALL_NUMBER ? Remaining : 0.0; }
        void Clear(){Remaining=0; Strength=0;}
        bool IsActive() const{return Remaining>UE_SMALL_NUMBER;}
        void Apply(double Seconds,double Exposure)
        {
            if (!FMath::IsFinite(Seconds)||Seconds<=0||!FMath::IsFinite(Exposure)||Exposure<=0||Exposure>1.2) return;
            Remaining=FMath::Max(Remaining,FMath::Min(Seconds,3.0));
            Strength=FMath::Max(Strength,Exposure);
        }
        void Advance(double Seconds)
        {
            if (!FMath::IsFinite(Seconds)||Seconds<=0) return;
            Remaining=FMath::Max(0.0,Remaining-Seconds);
            if (!IsActive()) Clear();
        }
        double GripMultiplier() const{return IsActive()?1-0.35*Strength:1;}
        double AccelerationMultiplier() const{return IsActive()?1-0.25*Strength:1;}
    };
}
