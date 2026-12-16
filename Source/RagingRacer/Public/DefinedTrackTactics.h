#pragma once
#include "TrackRoadGeometry.h"
#include "ArcadeDriveState.h"
namespace RagingRacer
{
    // Tactical horizon is independent of the short steering lookahead.
    inline bool DefinedStraightHorizon(const FTrackDefinition& D,int32 Gate,int64 Progress,
        const FVector& P,FVector& Forward,double& Remaining)
    {
        double S=0,Start=0,End=0,W=0;
        FVector Center;
        if(!D.ProjectExpectedSector(Progress,Gate,P,S,Start,End)||
            !D.Sample(S,Center,Forward,W))return false;
        // A tolerated projection just past the required gate is clamped
        // to the gate, not interpreted as another full circuit.
        Remaining=FMath::Min(3000.0,End-S);
        // Keep optional maneuvers away from any change in segment heading.
        for(double Step=100;Step<=Remaining;Step+=100)
        {
            FVector Q,F;double Width;
            if(!D.Sample(S+Step,Q,F,Width))return false;
            if(FVector::DotProduct(F,Forward)<.995){Remaining=Step-100;break;}
        }
        return Remaining>=100;
    }
    struct FUpcomingBend
    {
        double Distance=0,DirectionDot=1,HalfWidth=0;
    };
    // Sector-constrained projection prevents selecting an unrelated nearby
    // segment. Unlike the optional maneuver horizon, look past a gate if
    // the next bend lies just beyond it.
    inline bool FindUpcomingBend(const FTrackDefinition& D,int32 Gate,int64 Progress,
        const FVector& Position,FUpcomingBend& Out)
    {
        double S=0,Start=0,End=0;
        if(!D.ProjectExpectedSector(Progress,Gate,Position,S,Start,End))return false;
        FVector P,F;double Width=0;
        if(!D.Sample(S,P,F,Width))return false;
        for(double Step=100.;Step<=2400.;Step+=100.)
        {
            FVector Q,Next;double NextWidth=0;
            if(!D.Sample(S+Step,Q,Next,NextWidth))return false;
            const double Dot=FMath::Clamp(FVector::DotProduct(F,Next),-1.,1.);
            if(Dot<.985)
            {
                Out={Step-100.,Dot,FMath::Min(Width,NextWidth)};
                return true;
            }
        }
        return false;
    }
    // Zero denotes no advisory. The cap only reduces the requested AI pace;
    // no modification to grip, actual braking force, or vehicle stats.
    inline double BendApproachSpeed(const FUpcomingBend& Bend,const FArcadeDriveTuning& T,
        double BrakeMargin)
    {
        if(!FMath::IsFinite(Bend.Distance)||Bend.Distance<0||Bend.Distance>2400||
            !FMath::IsFinite(Bend.DirectionDot)||Bend.DirectionDot< -1||Bend.DirectionDot>=.985||
            !FMath::IsFinite(Bend.HalfWidth)||Bend.HalfWidth<=0||
            !FMath::IsFinite(T.Grip)||T.Grip<=0||!FMath::IsFinite(T.Brake)||T.Brake<=0||
            !FMath::IsFinite(BrakeMargin)||BrakeMargin<=0)return 0;
        const double Severity=FMath::Clamp((1.-Bend.DirectionDot)/.7,0.,1.);
        const double Grip=FMath::Sqrt(FMath::Clamp(T.Grip/6.,.35,1.3));
        const double Width=FMath::Sqrt(FMath::Clamp(Bend.HalfWidth/850.,.55,1.1));
        const double Entry=FMath::Clamp(FMath::Lerp(1250.,850.,Severity)*Grip*Width,650.,1500.);
        const double Available=FMath::Max(0.,Bend.Distance-200.);
        return FMath::Sqrt(Entry*Entry+2.*T.Brake*.65*Available/BrakeMargin);
    }
    inline double DefinedBendSpeedLimit(const FTrackDefinition& D,int32 Gate,int64 Progress,
        const FVector& P,const FArcadeDriveTuning& T,double BrakeMargin)
    {
        FUpcomingBend Bend;
        return FindUpcomingBend(D,Gate,Progress,P,Bend)?BendApproachSpeed(Bend,T,BrakeMargin):0.;
    }
    inline bool DefinedTacticalChord(const FTrackRoadPlan& Road,const FVector& A,const FVector& B,double Clearance)
    {
        if(A.ContainsNaN()||B.ContainsNaN()||FMath::Abs(A.Z-B.Z)>100||
            !FMath::IsFinite(Clearance)||Clearance<0.)return false;
        const double Distance=FVector::Dist2D(A,B);
        // Reject out-of-range maneuvers rather than silently increasing
        // sample spacing beyond the 50 cm safety resolution.
        if(!FMath::IsFinite(Distance)||Distance>3200.)return false;
        const int32 Steps=FMath::Clamp(FMath::CeilToInt(Distance/50.),1,64);
        for(int32 I=0;I<=Steps;++I)
            if(!IsInsideRoad(Road,FMath::Lerp(A,B,double(I)/Steps),Clearance))return false;
        return true;
    }
    inline double DefinedPickupScore(const FTrackRoadPlan& Road,const FVector& P,const FVector& F,
        double Remaining,const FVector& Candidate,double Need)
    {
        if(P.ContainsNaN()||F.ContainsNaN()||Candidate.ContainsNaN()||!FMath::IsFinite(Remaining))return 0;
        const FVector D=Candidate-P;
        const double Along=FVector::DotProduct(D,F),Distance=D.Size2D();
        if(!FMath::IsFinite(Need)||Need<=0||Remaining<1600||Distance<80||Distance>1600||
            Along<100||Along>Remaining-650||
            FMath::Abs(FVector::DotProduct(D,FVector::CrossProduct(FVector::UpVector,F)))>450||
            !DefinedTacticalChord(Road,P,Candidate,150))return 0;
        // Penalize lateral diversion in addition to travel distance.
        // A straight-ahead pickup keeps its original score.
        const double Alignment=FMath::Clamp(Along/Distance,0.,1.);
        return Need/(1+Distance/800+2.*(1.-Alignment));
    }
    inline bool DefinedPassTarget(const FTrackRoadPlan& Road,const FVector& P,const FVector& F,
        double Remaining,const FVector& Lead,int32 Side,FVector& Out)
    {
        if((Side!=-1&&Side!=1)||Remaining<1800)return false;
        const FVector Right=FVector::CrossProduct(FVector::UpVector,F);
        const double Gap=FVector::DotProduct(Lead-P,F);
        const double Offset=FVector::DotProduct(Lead-P,Right)+Side*340;
        if(Gap<=0||FMath::Abs(Offset)>650)return false;
        const FVector T=P+F*FMath::Clamp(Gap*.65,350.0,850.0)+Right*Offset;
        if(!DefinedTacticalChord(Road,P,T,150))return false;
        Out=T;return true;
    }
    inline bool DefinedDefenseTarget(const FTrackRoadPlan& Road,const FVector& P,const FVector& F,
        double Remaining,int32 Side,FVector& Out)
    {
        if((Side!=-1&&Side!=1)||Remaining<2600)return false;
        const FVector T=P+F*850+FVector::CrossProduct(FVector::UpVector,F)*(Side*180);
        if(!DefinedTacticalChord(Road,P,T,150))return false;
        Out=T;return true;
    }
}
