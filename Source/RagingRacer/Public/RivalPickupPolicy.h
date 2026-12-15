#pragma once
#include "GreyboxPickupLayout.h"
namespace RagingRacer
{
    // Bounded local diversion on the current straight, never a shortcut.
    inline double PickupNeed(EPickupKind Kind,double HealthFraction,double AmmoFraction)
    {
        if(!FMath::IsFinite(HealthFraction)||!FMath::IsFinite(AmmoFraction)) return 0;
        if(Kind==EPickupKind::Repair) return HealthFraction<.75?2.0*(1-FMath::Clamp(HealthFraction,0.0,1.0)):0;
        if(Kind==EPickupKind::Recharge) return AmmoFraction<.55?1-FMath::Clamp(AmmoFraction,0.0,1.0):0;
        return 0;
    }
    inline double PickupRouteScore(const FGreyboxCourse& Course,const FVector& Position,const FVector& Corner,
        const FVector& Candidate,double Need)
    {
        if(Position.ContainsNaN()||Corner.ContainsNaN()||Candidate.ContainsNaN()||!FMath::IsFinite(Need)||Need<=0) return 0;
        const FVector Route=Corner-Position;
        const FVector Delta=Candidate-Position;
        const double Remaining=Route.Size2D(),Distance=Delta.Size2D();
        if(Remaining<1600||Distance<80||Distance>1600||FMath::Abs(Delta.Z)>100) return 0;
        const FVector Direction=Route.GetSafeNormal2D();
        const double Along=FVector::DotProduct(Delta,Direction);
        if(Along<100||Along>Remaining-650||FMath::Abs(FVector::DotProduct(Delta,FVector::CrossProduct(FVector::UpVector,Direction)))>450) return 0;
        for(int32 I=0;I<=8;++I)
            if(!Course.IsClearRoadPosition(FMath::Lerp(Position,Candidate,I/8.0),110)) return 0;
        // Never divert across an unpassed gate plane; resume the normal route first.
        for(const auto& Gate:Course.Gates())
        {
            const double A=FVector::DotProduct(Position-Gate.Center,Gate.Forward);
            const double B=FVector::DotProduct(Candidate-Gate.Center,Gate.Forward);
            if(A<0&&B>=0&&FMath::Abs(A)<1800) return 0;
        }
        return Need/(1+Distance/800);
    }
}
