#pragma once
#include "GreyboxCourse.h"
#include "TrackCenterline.h"
namespace RagingRacer
{
    // Choose a reachable centreline waypoint on the rectangular ring.
    // A missed gate is recovered from its negative side, never credited by navigation.
    struct FRivalRouteTarget
    {
        FVector Point=FVector::ZeroVector;
        bool bRecovering=false;
    };
    inline FRivalRouteTarget ResolveRivalRoute(const FGreyboxCourse& C,int32 NextGate,const FVector& Position,double Lane,double Speed=0,bool bWasRecovering=false)
    {
        if(NextGate<0||NextGate>=4||Position.ContainsNaN()) return {Position,true};
        const auto Gate=C.Gates()[NextGate];
        const FVector Before=Gate.Center-Gate.Forward*450;
        const FVector After=Gate.Center+Gate.Forward*450;
        const double Signed=FVector::DotProduct(Position-Gate.Center,Gate.Forward);
        const FVector Right=FVector::CrossProduct(FVector::UpVector,Gate.Forward);
        const double Cross=FMath::Abs(FVector::DotProduct(Position-Gate.Center,Right));
        // A racer beyond the required gate must return to the approach side.
        // On another leg, follow the ring backwards via corners, not through its interior.
        const FVector Corners[]={C.Corner(0,0),C.Corner(1,0),C.Corner(2,0),C.Corner(3,0)};
        const FVector Starts[]={Corners[3],Corners[0],Corners[1],Corners[2]};
        double Best=MAX_dbl;
        int32 Leg=0;
        for(int32 I=0;I<4;++I)
        {
            const FVector D=Corners[I]-Starts[I];
            const double T=FMath::Clamp(FVector::DotProduct(Position-Starts[I],D)/D.SizeSquared(),0.0,1.0);
            const double Dist=FVector::DistSquared2D(Position,Starts[I]+D*T);
            if(Dist<Best){Best=Dist;Leg=I;}
        }
        // At a corner, prefer the gate leg if it is equally close.
        const FVector GD=Corners[NextGate]-Starts[NextGate];
        const double GT=FMath::Clamp(FVector::DotProduct(Position-Starts[NextGate],GD)/GD.SizeSquared(),0.0,1.0);
        if(FVector::DistSquared2D(Position,Starts[NextGate]+GD*GT)<=Best+1) Leg=NextGate;
        if(Leg==NextGate)
        {
            if(Signed>=0||(bWasRecovering&&Signed>-400)) return {Before,true};
            if(Cross>500) return {Before,true};
            // Drive through rather than stop on the gate plane.
            return {After+Right*FMath::Clamp(Lane,-200.0,200.0),false};
        }
        // The leg immediately preceding the required gate is normal route progress.
        if((Leg+1)%4==NextGate) return {SafeCornerAim(C,Position,Corners[Leg],After,Speed),false};
        // Otherwise return along the shortest ring direction toward the required leg.
        const int32 Forward=(NextGate-Leg+4)%4;
        const FVector Corner=Forward<=2?Corners[Leg]:Starts[Leg];
        const FVector Beyond=Forward<=2?Corners[(Leg+1)%4]:Starts[(Leg+3)%4];
        const FVector Target=SafeCornerAim(C,Position,Corner,Beyond,Speed);
        return {Target,true};
    }
}
