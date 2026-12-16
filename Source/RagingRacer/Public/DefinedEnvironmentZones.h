#pragma once
#include "TrackRoadGeometry.h"
namespace RagingRacer
{
    enum class EDefinedZoneKind : uint8 { Ice, Mud, Heat, ShallowWater, DeepWater, Wind, Corrosion, HighGravity, LowGravity, Spores, Gravel, Lunar, Urban, CorrosiveMist, OrganicFloor, ZeroGravity, SlickPavement };
    struct FDefinedEnvironmentZone
    {
        EDefinedZoneKind Kind=EDefinedZoneKind::Ice;
        double Start=0,End=0;
        double WindSide=1; // +1 along Up cross Forward (right in UE XY), -1 opposite
    };
    inline bool ValidateDefinedZones(const FTrackDefinition& D,const TArray<FDefinedEnvironmentZone>& Zones)
    {
        if(D.GetLength()<=0||Zones.Num()>64)return false;
        double Previous=0;
        for(const auto& Z:Zones)
        {
            if(!FMath::IsFinite(Z.Start)||!FMath::IsFinite(Z.End)||Z.Start<Previous||
                Z.End-Z.Start<200||Z.End>D.GetLength())return false;
            if(Z.Kind==EDefinedZoneKind::Wind && Z.WindSide!=1 && Z.WindSide!=-1)return false;
            Previous=Z.End;
        }
        return true;
    }
    inline TArray<FDefinedEnvironmentZone> DefinedWorldZones(const FString& World)
    {
        if(World==TEXT("P12"))return {{EDefinedZoneKind::Urban,4500,14000},{EDefinedZoneKind::SlickPavement,30000,36500},{EDefinedZoneKind::Urban,65000,73000},{EDefinedZoneKind::SlickPavement,97000,106000}};
        if(World==TEXT("P11"))return {{EDefinedZoneKind::Lunar,4500,12000},{EDefinedZoneKind::ZeroGravity,25000,31000},{EDefinedZoneKind::Lunar,66500,74500},{EDefinedZoneKind::ZeroGravity,100000,108000}};
        if(World==TEXT("P10"))return {{EDefinedZoneKind::Gravel,14500,20500},{EDefinedZoneKind::Gravel,33500,38200},{EDefinedZoneKind::Gravel,69000,75000}};
        if(World==TEXT("P09"))return {{EDefinedZoneKind::OrganicFloor,12000,17000},{EDefinedZoneKind::Spores,21000,25000},{EDefinedZoneKind::OrganicFloor,55500,61000},{EDefinedZoneKind::Spores,75000,81000}};
        if(World==TEXT("P08"))return {{EDefinedZoneKind::HighGravity,4500,10500},{EDefinedZoneKind::LowGravity,24000,30000},{EDefinedZoneKind::HighGravity,43500,48000},{EDefinedZoneKind::LowGravity,71500,78000}};
        if(World==TEXT("P07"))return {{EDefinedZoneKind::Corrosion,12000,15500},{EDefinedZoneKind::CorrosiveMist,19500,23500},{EDefinedZoneKind::Corrosion,50000,54500},{EDefinedZoneKind::CorrosiveMist,67500,72500}};
        if(World==TEXT("P06"))return {{EDefinedZoneKind::Wind,4000,9500,1},{EDefinedZoneKind::Wind,21000,25000,-1},{EDefinedZoneKind::Wind,38000,42000,1},{EDefinedZoneKind::Wind,62000,67500,-1}};
        if(World==TEXT("P05"))return {{EDefinedZoneKind::ShallowWater,11200,15500},{EDefinedZoneKind::DeepWater,18500,22000},{EDefinedZoneKind::ShallowWater,33000,37000},{EDefinedZoneKind::DeepWater,50000,55000}};
        if(World==TEXT("P04"))return {{EDefinedZoneKind::Heat,13000,14500},{EDefinedZoneKind::Heat,26000,28000},{EDefinedZoneKind::Heat,40500,43000}};
        if(World==TEXT("P03"))return {{EDefinedZoneKind::Mud,11500,14500},{EDefinedZoneKind::Mud,27500,30500},{EDefinedZoneKind::Mud,37500,40000}};
        if(World==TEXT("P02"))return {{EDefinedZoneKind::Ice,12000,15000},{EDefinedZoneKind::Ice,30000,33500}};
        return {};
    }
    inline const FDefinedEnvironmentZone* FindDefinedZone(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& Position)
    {
        if(!IsInsideRoad(Road,Position,0))return nullptr;
        double S=0,Offset=0;
        if(!D.ProjectNearest(Position,S,Offset))return nullptr;
        for(const auto& Z:Zones)if(S>=Z.Start&&S<Z.End)return &Z;
        return nullptr;
    }
    inline int32 DefinedWaterDepthAt(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& Position)
    {
        const auto* Zone=FindDefinedZone(D,Road,Zones,Position);
        if(!Zone)return 0;
        if(Zone->Kind==EDefinedZoneKind::ShallowWater)return 1;
        if(Zone->Kind==EDefinedZoneKind::DeepWater)return 2;
        return 0;
    }
    inline double DefinedGravityAt(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& Position)
    {
        const auto* Zone=FindDefinedZone(D,Road,Zones,Position);
        if(!Zone || Position.Z<0 || Position.Z>450)return 1.0;
        if(Zone->Kind==EDefinedZoneKind::HighGravity)return 2.5;
        if(Zone->Kind==EDefinedZoneKind::LowGravity)return 0.35;
        return 1.0;
    }
    inline int32 DefinedOrganicZoneAt(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& Position)
    {
        const auto* Zone=FindDefinedZone(D,Road,Zones,Position);
        if(!Zone || Position.Z<0)return 0;
        if(Zone->Kind==EDefinedZoneKind::OrganicFloor && Position.Z<=180)return 1;
        if(Zone->Kind==EDefinedZoneKind::Spores && Position.Z<=450)return 2;
        return 0;
    }
    inline bool IsDefinedGravel(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& Position)
    {
        const auto* Zone=FindDefinedZone(D,Road,Zones,Position);
        return Zone && Zone->Kind==EDefinedZoneKind::Gravel && Position.Z>=0 && Position.Z<=180;
    }
    // Selene retains its legacy .35g ambient arcade gravity; only these
    // local zones enable extended flight. Caller must select the lunar world.
    inline double DefinedLunarGravityAt(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& Position)
    {
        if(Position.ContainsNaN())return 1.0;
        const auto* Zone=FindDefinedZone(D,Road,Zones,Position);
        if(Zone && Position.Z>=0 && Position.Z<=500)
        {
            if(Zone->Kind==EDefinedZoneKind::Lunar)return .16;
            if(Zone->Kind==EDefinedZoneKind::ZeroGravity)return 0.0;
        }
        return .35;
    }
    inline int32 DefinedUrbanZoneAt(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& Position)
    {
        const auto* Zone=FindDefinedZone(D,Road,Zones,Position);
        if(!Zone || Position.Z<0 || Position.Z>180)return 0;
        if(Zone->Kind==EDefinedZoneKind::Urban)return 1;
        if(Zone->Kind==EDefinedZoneKind::SlickPavement)return 2;
        return 0;
    }
    // Overlay quads on short straight subsegments; never affect collision.
    inline bool BuildDefinedZoneOverlay(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const FDefinedEnvironmentZone& Zone,TArray<FVector>& Vertices,TArray<int32>& Indices)
    {
        if(!ValidateDefinedZones(D,{Zone}))return false;
        TArray<FVector> V;TArray<int32> T;
        for(double S=Zone.Start;S<Zone.End;)
        {
            const double End=FMath::Min(S+100.0,Zone.End);
            FVector A,B,F1,F2;double W1,W2;
            if(!D.Sample(S,A,F1,W1)||!D.Sample(End,B,F2,W2))return false;
            // Do not bridge corners with overlay geometry.
            if(FVector::DotProduct(F1,F2)<.999){S=End;continue;}
            const double W=FMath::Min(D.PhysicalHalfWidth(S),D.PhysicalHalfWidth(End))-100;
            if(W<=0){S=End;continue;}
            const FVector R=FVector::CrossProduct(FVector::UpVector,F1)*W;
            const FVector Q[]={A-R,A+R,B-R,B+R};
            bool Clear=true;
            for(const auto& P:Q)if(!IsInsideRoad(Road,P,50))Clear=false;
            if(Clear)
            {
                const int32 Base=V.Num();
                for(const auto& P:Q)V.Add(P-FVector(0,0,117));
                T.Append({Base,Base+1,Base+2,Base+1,Base+3,Base+2});
            }
            S=End;
        }
        if(V.IsEmpty())return false;
        Vertices=MoveTemp(V);Indices=MoveTemp(T);return true;
    }
}
