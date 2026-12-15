#pragma once
#include "TrackRoadGeometry.h"
#include "DefinedPickupLayout.h"
namespace RagingRacer
{
    inline FTrackDefinition MakeDesertPrototype()
    {
        FTrackDefinition D;
        D.Initialize({FVector(0,0,120),FVector(9000,0,120),FVector(13000,4000,120),
            FVector(11000,10000,120),FVector(5000,12000,120),FVector(-3000,7000,120)},
            {850,850,450,850,850,850},{2000,11000,18000,25000,33000});
        return D;
    }
    inline TArray<FPickupSlot> MakeDesertPickups(const FTrackDefinition& D,int32 Seed)
    {
        return MakeDefinedPickupLayout(D,Seed);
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
