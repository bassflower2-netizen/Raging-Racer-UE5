#pragma once
#include "GreyboxPickupLayout.h"
namespace RagingRacer
{
    // Bounded local diversion on the current straight, never a shortcut.
    inline double PickupNeed(EPickupKind Kind,double HealthFraction,double AmmoFraction)
    {
        if(!FMath::IsFinite(HealthFraction)||!FMath::IsFinite(AmmoFraction)||
            HealthFraction<=0.||HealthFraction>1.||AmmoFraction<0.||AmmoFraction>1.) return 0;
        if(Kind==EPickupKind::Repair) return HealthFraction<.75?2.0*(1-FMath::Clamp(HealthFraction,0.0,1.0)):0;
        if(Kind==EPickupKind::Recharge) return AmmoFraction<.55?1-FMath::Clamp(AmmoFraction,0.0,1.0):0;
        return 0;
    }
    // Front and rear ammunition have different tactical uses. A full rear
    // magazine must not hide an empty front magazine (or vice versa).
    inline double RivalResourceNeed(EPickupKind Kind,double Health,double FrontAmmo,double RearAmmo)
    {
        if(!FMath::IsFinite(Health)||!FMath::IsFinite(FrontAmmo)||!FMath::IsFinite(RearAmmo)||
            Health<=0||Health>1||FrontAmmo<0||FrontAmmo>1||RearAmmo<0||RearAmmo>1)return 0;
        if(Kind==EPickupKind::Repair)
            return PickupNeed(Kind,Health,1.)*(Health<=.30?1.25:1.);
        if(Kind!=EPickupKind::Recharge)return 0;
        const double FrontNeed=FrontAmmo<.55?.85*(1.-FrontAmmo):0.;
        const double RearNeed=RearAmmo<.40?.55*(1.-RearAmmo):0.;
        return FMath::Max(FrontNeed,RearNeed);
    }
    inline double PickupCommitmentScore(double Score,bool PreviouslySelected)
    {
        // A small preference avoids chasing alternating pickups. It cannot
        // make an otherwise rejected candidate eligible.
        if(!FMath::IsFinite(Score)||Score<.22)return 0.;
        return Score*(PreviouslySelected?1.12:1.);
    }
    // Only a validated, reachable repair candidate may interrupt optional
    // passing. Mandatory checkpoint/collision recovery retains precedence.
    inline bool PrioritizeRivalRepair(double Health,bool RepairSelected,double Score)
    {
        return FMath::IsFinite(Health)&&Health>0&&Health<=.40&&RepairSelected&&
            FMath::IsFinite(Score)&&Score>=.22;
    }
    // A lateral pickup diversion is not a racing line. Reduce requested
    // speed only for meaningful lateral deviation, never increase it.
    inline double PickupApproachSpeedLimit(const FVector& Route,const FVector& Aim,double Grip)
    {
        if(Route.ContainsNaN()||Aim.ContainsNaN()||!FMath::IsFinite(Grip)||Grip<=0||
            Route.Size2D()<100.||Aim.Size2D()<80.)return 0.;
        const double Alignment=FVector::DotProduct(Route.GetSafeNormal2D(),Aim.GetSafeNormal2D());
        if(Alignment>=.985||Alignment<=0.)return 0.;
        const double Severity=FMath::Clamp((.985-Alignment)/.30,0.,1.);
        const double GripFactor=FMath::Sqrt(FMath::Clamp(Grip/6.,.4,1.));
        return FMath::Lerp(1800.,950.,Severity)*GripFactor;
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
        // Limit road-clearance sample spacing to 50 cm, matching the
        // defined-track tactical chord resolution rather than eight steps.
        const int32 Steps=FMath::Max(1,FMath::CeilToInt(Distance/50.));
        for(int32 I=0;I<=Steps;++I)
            if(!Course.IsClearRoadPosition(FMath::Lerp(Position,Candidate,double(I)/Steps),110)) return 0;
        // Never divert across an unpassed gate plane; resume the normal route first.
        for(const auto& Gate:Course.Gates())
        {
            const double A=FVector::DotProduct(Position-Gate.Center,Gate.Forward);
            const double B=FVector::DotProduct(Candidate-Gate.Center,Gate.Forward);
            if(A<0&&B>=0&&FMath::Abs(A)<1800) return 0;
        }
        // Penalize lateral diversion in addition to travel distance.
        // A straight-ahead pickup keeps its original score.
        const double Alignment=FMath::Clamp(Along/Distance,0.,1.);
        return Need/(1+Distance/800+2.*(1.-Alignment));
    }
}
