#pragma once
#include "TrackRoadGeometry.h"
#include "GreyboxPickupLayout.h"
namespace RagingRacer
{
    inline FTrackDefinition MakeDesertPrototype()
    {
        FTrackDefinition D;
        D.Initialize({FVector(0,0,120),FVector(9000,0,120),FVector(13000,4000,120),
            FVector(11000,10000,120),FVector(5000,12000,120),FVector(-3000,7000,120)},
            {650,650,650,650,650,650},{2000,11000,18000,25000,33000});
        return D;
    }
    inline TArray<FPickupSlot> MakeDesertPickups(const FTrackDefinition& D,int32 Seed)
    {
        TArray<FPickupSlot> Result;
        FRandomStream RNG(Seed);
        for(int32 I=0;I<12;++I)
        {
            FVector P,F;double W;
            if(!D.Sample(4000+(I+.25+RNG.FRand()*.5)*(D.GetLength()-5000)/12,P,F,W))return {};
            // Centreline only until arbitrary width clearance is integrated.
            Result.Add({P,static_cast<EPickupKind>(I%3)});
        }
        return Result;
    }
    inline bool DesertRouteAim(const FTrackDefinition& D,int32 Gate,int64 Progress,const FVector& P,double Speed,FVector& Out)
    {
        double Fraction;
        if(!D.SectorFraction(Progress,Gate,P,Fraction))return false;
        const auto& G=D.GetGateDistances();
        const double Start=Progress==0?0:G[(Gate+G.Num()-1)%G.Num()];
        double End=G[Gate];if(End<=Start)End+=D.GetLength();
        const double S=Start+Fraction*(End-Start);
        FVector Forward;double W;
        return D.Sample(FMath::Min(S+FMath::Clamp(Speed*.55,450.0,750.0),End+300),Out,Forward,W);
    }
}
