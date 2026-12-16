#pragma once
#include "TrackRoadGeometry.h"
#include "DefinedTrackObstacles.h"
#include "GreyboxPickupLayout.h"
namespace RagingRacer
{
    // Bounded seeded layout, four of each kind; no pickups in the grid or gate approach.
    inline TArray<FPickupSlot> MakeDefinedPickupLayout(const FTrackDefinition& D,int32 Seed,
        const TArray<FDefinedEnvironmentZone>& Zones={})
    {
        FTrackRoadPlan Road;
        if(!BuildTrackRoadPlan(D,Road)||D.GetLength()<18000)return {};
        TArray<FDefinedTrackObstacle> Obstacles;
        if(!BuildDefinedTrackObstacles(D,Road,Zones,Obstacles))return {};
        FRandomStream RNG(Seed);
        TArray<FPickupSlot> Result;
        TArray<EPickupKind> Kinds;
        for(int32 I=0;I<12;++I)Kinds.Add(static_cast<EPickupKind>(I%3));
        for(int32 I=Kinds.Num()-1;I>0;--I)Kinds.Swap(I,RNG.RandRange(0,I));
        const double L=D.GetLength(),Start=D.GetGateDistances()[0];
        const double Span=L-5000;
        for(int32 I=0;I<12;++I)
        {
            bool Added=false;
            for(int32 Attempt=0;Attempt<64&&!Added;++Attempt)
            {
                const double S=FMath::Fmod(Start+2000+(I+RNG.FRand())*Span/12,L);
                bool NearGate=false;
                for(double G:D.GetGateDistances())
                {
                    const double Gap=FMath::Abs(S-G);
                    if(FMath::Min(Gap,L-Gap)<400){NearGate=true;break;}
                }
                if(NearGate)continue;
                FVector P,F;double W;
                if(!D.Sample(S,P,F,W))continue;
                const double Lane=FMath::Min(450.0,D.PhysicalHalfWidth(S)-240);
                if(Lane<0)continue;
                const FVector Candidate=P+FVector::CrossProduct(FVector::UpVector,F)*RNG.FRandRange(-Lane,Lane);
                if(!IsInsideRoad(Road,Candidate,240)||!ClearsDefinedObstacles(Obstacles,Candidate))continue;
                bool Separated=true;
                for(const auto& Existing:Result)
                    if(FVector::DistSquared2D(Candidate,Existing.Position)<FMath::Square(500.0)){Separated=false;break;}
                if(!Separated)continue;
                Result.Add({Candidate,Kinds[I]});Added=true;
            }
            if(!Added)return {};
        }
        return Result;
    }
}
