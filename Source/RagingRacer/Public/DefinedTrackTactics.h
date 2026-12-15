#pragma once
#include "TrackRoadGeometry.h"
namespace RagingRacer
{
    // Tactical horizon is independent of the short steering lookahead.
    inline bool DefinedStraightHorizon(const FTrackDefinition& D,int32 Gate,int64 Progress,
        const FVector& P,FVector& Forward,double& Remaining)
    {
        double S=0,Offset=0,Fraction=0,W=0;
        FVector Center;
        if(!D.ProjectNearest(P,S,Offset)||!D.SectorFraction(Progress,Gate,P,Fraction)||
            !D.Sample(S,Center,Forward,W))return false;
        const double L=D.GetLength();
        const double ToGate=FMath::Fmod(D.GetGateDistances()[Gate]-S+L,L);
        Remaining=FMath::Min(3000.0,ToGate);
        // Keep optional maneuvers away from any change in segment heading.
        for(double Step=100;Step<=Remaining;Step+=100)
        {
            FVector Q,F;double Width;
            if(!D.Sample(S+Step,Q,F,Width))return false;
            if(FVector::DotProduct(F,Forward)<.995){Remaining=Step-100;break;}
        }
        return Remaining>=100;
    }
    inline bool DefinedTacticalChord(const FTrackRoadPlan& Road,const FVector& A,const FVector& B,double Clearance)
    {
        if(A.ContainsNaN()||B.ContainsNaN()||FMath::Abs(A.Z-B.Z)>100)return false;
        const int32 Steps=FMath::Clamp(FMath::CeilToInt(FVector::Dist2D(A,B)/50),1,64);
        for(int32 I=0;I<=Steps;++I)
            if(!IsInsideRoad(Road,FMath::Lerp(A,B,double(I)/Steps),Clearance))return false;
        return true;
    }
    inline double DefinedPickupScore(const FTrackRoadPlan& Road,const FVector& P,const FVector& F,
        double Remaining,const FVector& Candidate,double Need)
    {
        const FVector D=Candidate-P;
        const double Along=FVector::DotProduct(D,F),Distance=D.Size2D();
        if(!FMath::IsFinite(Need)||Need<=0||Remaining<1600||Distance<80||Distance>1600||
            Along<100||Along>Remaining-650||
            FMath::Abs(FVector::DotProduct(D,FVector::CrossProduct(FVector::UpVector,F)))>450||
            !DefinedTacticalChord(Road,P,Candidate,150))return 0;
        return Need/(1+Distance/800);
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
