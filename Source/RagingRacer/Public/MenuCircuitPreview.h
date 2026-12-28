#pragma once
#include "DefinedWorldCatalog.h"
#include "DefinedEnvironmentZones.h"
#include "MinimapProjection.h"

namespace RagingRacer
{
    // One world at a time. Coordinates are normalized and match the racing
    // minimap's north-up orientation. Rebuild only when the selection changes.
    struct FMenuCircuitPreview
    {
        struct FZoneStroke
        {
            FVector2D A,B;
            EDefinedZoneKind Kind;
        };
        FString World;
        TArray<FVector2D> Outline;
        TArray<FZoneStroke> Strokes;
        FVector2D Start=FVector2D::ZeroVector,Forward=FVector2D::ZeroVector;
        int32 LengthMeters=0;

        const TCHAR* Terrain() const
        {
            if(Strokes.IsEmpty())return TEXT("DESERT");
            using Z=EDefinedZoneKind;
            switch(Strokes[0].Kind)
            {
                case Z::Ice:return TEXT("ICE");
                case Z::Mud:return TEXT("MUD");
                case Z::Heat:return TEXT("HEAT");
                case Z::ShallowWater:case Z::DeepWater:return TEXT("WATER");
                case Z::Wind:return TEXT("WIND");
                case Z::Corrosion:case Z::CorrosiveMist:return TEXT("ACID");
                case Z::HighGravity:case Z::LowGravity:return TEXT("GRAVITY");
                case Z::OrganicFloor:case Z::Spores:return TEXT("SPORES");
                case Z::Gravel:return TEXT("GRAVEL");
                case Z::Lunar:case Z::ZeroGravity:return TEXT("LOW G");
                case Z::Urban:case Z::SlickPavement:return TEXT("CITY");
            }
            return TEXT("--");
        }

        bool Select(const FString& Id)
        {
            if(Id==World)return !Outline.IsEmpty();
            FMenuCircuitPreview Next;
            Next.World=Id;
            const bool Valid=Next.Build();
            if(!Valid)Next.Outline=TArray<FVector2D>{};
            *this=MoveTemp(Next);
            return Valid;
        }
    private:
        bool Build()
        {
            FTrackDefinition Track;
            if(!ResolveDefinedWorld(World,Track))return false;
            const auto& Nodes=Track.GetNodes();
            const auto Zones=DefinedWorldZones(World);
            FMinimapProjection Map;
            if(!ValidateDefinedZones(Track,Zones)||!FMinimapProjection::Build(Nodes,{.5,.5},{.80,.80},Map))return false;
            LengthMeters=FMath::RoundToInt(Track.GetLength()/100.);
            FVector Gate,Tangent;
            double Width;
            if(!Track.Sample(Track.GetGateDistances()[0],Gate,Tangent,Width)||!Map.Project(Gate,Start))return false;
            Forward=FVector2D(Tangent.Y,-Tangent.X);
            double Distance=0.;
            for(int32 I=0;I<Nodes.Num();++I)
            {
                const auto& A=Nodes[I];
                const auto& B=Nodes[(I+1)%Nodes.Num()];
                FVector2D Point;
                if(!Map.Project(A,Point))return false;
                Outline.Add(Point);
                // Split a zone at every bend so its highlight stays on the road.
                const double Length=FVector::Dist2D(A,B);
                for(const auto& Zone:Zones)
                {
                    const double Begin=FMath::Max(Zone.Start,Distance);
                    const double End=FMath::Min(Zone.End,Distance+Length);
                    if(Begin>=End)continue;
                    FZoneStroke Stroke;
                    Stroke.Kind=Zone.Kind;
                    if(!Map.Project(FMath::Lerp(A,B,(Begin-Distance)/Length),Stroke.A)||
                       !Map.Project(FMath::Lerp(A,B,(End-Distance)/Length),Stroke.B))return false;
                    Strokes.Add(Stroke);
                }
                Distance+=Length;
            }
            return true;
        }
    };
}
