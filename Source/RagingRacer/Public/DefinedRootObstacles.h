#pragma once
#include "DefinedEnvironmentZones.h"
namespace RagingRacer
{
    struct FDefinedRootObstacle
    {
        FVector Center;
        FVector Forward;
        FVector Size;
    };
    // Place one small blocking root at alternating edges of organic floor
    // sections. Conservative bounds leave the central racing line open.
    inline bool BuildDefinedRootObstacles(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,TArray<FDefinedRootObstacle>& Out)
    {
        TArray<FDefinedRootObstacle> Roots;
        if(!ValidateDefinedZones(D,Zones))return false;
        for(const auto& Zone:Zones)
        {
            if(Zone.Kind!=EDefinedZoneKind::OrganicFloor)continue;
            const double S=Zone.Start+500;
            if(S+250>=Zone.End)return false;
            FVector P,F;double W;
            if(!D.Sample(S,P,F,W))return false;
            const double HalfWidth=D.PhysicalHalfWidth(S);
            const double Offset=HalfWidth-200;
            if(Offset<400)return false;
            const FVector Side=FVector::CrossProduct(FVector::UpVector,F);
            const FVector Center=P+Side*(Offset*(Roots.Num()%2?-1.0:1.0));
            for(double A:{-100.0,100.0})
                for(double B:{-80.0,80.0})
                    if(!IsInsideRoad(Road,Center+F*A+Side*B,60))return false;
            for(const auto& G:D.Gates())
                if(FVector::DistSquared2D(Center,G.Center)<FMath::Square(900.0))return false;
            Roots.Add({FVector(Center.X,Center.Y,45),F,FVector(200,160,90)});
        }
        Out=MoveTemp(Roots);
        return true;
    }
    inline bool ClearsDefinedRoots(const TArray<FDefinedRootObstacle>& Roots,const FVector& Position)
    {
        for(const auto& Root:Roots)
            if(FVector::DistSquared2D(Position,Root.Center)<FMath::Square(440.0))return false;
        return true;
    }
}
