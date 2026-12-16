#pragma once
#include "DefinedRootObstacles.h"
namespace RagingRacer
{
    enum class EDefinedObstacleKind : uint8 { Root, CanyonRock, Meteor, UrbanBarrier };
    struct FDefinedTrackObstacle
    {
        EDefinedObstacleKind Kind;
        FVector Center;
        FVector Forward;
        FVector Size;
    };
    // Same geometry feeds blocking meshes and pickup placement.
    inline bool BuildDefinedTrackObstacles(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,TArray<FDefinedTrackObstacle>& Out)
    {
        TArray<FDefinedRootObstacle> Roots;
        if(!BuildDefinedRootObstacles(D,Road,Zones,Roots))return false;
        TArray<FDefinedTrackObstacle> Result;
        for(const auto& Root:Roots)Result.Add({EDefinedObstacleKind::Root,Root.Center,Root.Forward,Root.Size});
        int32 RockIndex=0;
        for(const auto& Zone:Zones)
        {
            const bool bMeteor=Zone.Kind==EDefinedZoneKind::Lunar || Zone.Kind==EDefinedZoneKind::ZeroGravity;
            const bool bBarrier=Zone.Kind==EDefinedZoneKind::SlickPavement;
            if(Zone.Kind!=EDefinedZoneKind::Gravel && !bMeteor && !bBarrier)continue;
            const double S=Zone.Start+500;
            if(S+250>=Zone.End)return false;
            FVector P,F;double W;
            if(!D.Sample(S,P,F,W))return false;
            const double Offset=D.PhysicalHalfWidth(S)-230;
            if(Offset<(bBarrier?550.0:400.0))return false;
            const FVector Side=FVector::CrossProduct(FVector::UpVector,F);
            if(bBarrier)
            {
                // Paired roadside blockades narrow the lane without closing it.
                for(double Sign:{-1.0,1.0})
                {
                    const FVector C=P+Side*(Offset*Sign);
                    for(double A:{-140.0,140.0})
                        for(double B:{-90.0,90.0})
                            if(!IsInsideRoad(Road,C+F*A+Side*B,60))return false;
                    for(const auto& G:D.Gates())
                        if(FVector::DistSquared2D(C,G.Center)<FMath::Square(900.0))return false;
                    Result.Add({EDefinedObstacleKind::UrbanBarrier,FVector(C.X,C.Y,225),F,FVector(280,180,450)});
                }
                continue;
            }
            const FVector C=P+Side*(Offset*(RockIndex%2?-1.0:1.0));
            for(double A:{-110.0,110.0})
                for(double B:{-90.0,90.0})
                    if(!IsInsideRoad(Road,C+F*A+Side*B,60))return false;
            for(const auto& G:D.Gates())
                if(FVector::DistSquared2D(C,G.Center)<FMath::Square(900.0))return false;
            const double Height=bMeteor?140.0:100.0;
            Result.Add({bMeteor?EDefinedObstacleKind::Meteor:EDefinedObstacleKind::CanyonRock,
                FVector(C.X,C.Y,Height*.5),F,FVector(220,180,Height)});
            ++RockIndex;
        }
        Out=MoveTemp(Result);return true;
    }
    inline bool ClearsDefinedObstacles(const TArray<FDefinedTrackObstacle>& Obstacles,const FVector& Position)
    {
        for(const auto& Obstacle:Obstacles)
            if(FVector::DistSquared2D(Position,Obstacle.Center)<FMath::Square(450.0))return false;
        return true;
    }
}
