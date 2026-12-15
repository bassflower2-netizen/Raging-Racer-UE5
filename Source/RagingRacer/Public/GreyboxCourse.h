#pragma once
#include "TrackDefinition.h"

namespace RagingRacer
{
    // Provisional rectangular fixtures, not final planetary tracks.
    struct FGreyboxCourse
    {
        double Width = 5000;
        double Height = 5000;
        bool bVolcanic = false;
        bool bAquatic = false;
        bool bWindy = false;
        bool bCorrosive = false;
        bool bGravity = false;
        bool bOrganic = false;
        bool bCanyon = false;
        bool bLunar = false;
        bool bUrban = false;
        static bool Resolve(const FString& World, FGreyboxCourse& Out)
        {
            if (World == TEXT("P01")) { Out = {5000,5000}; return true; }
            if (World == TEXT("P02")) { Out = {7000,4000}; return true; }
            if (World == TEXT("P03")) { Out = {6000,8000}; return true; }
            if (World == TEXT("P04")) { Out = {8500,5500,true}; return true; }
            if (World == TEXT("P05")) { Out = {9000,6500,false,true}; return true; }
            if (World == TEXT("P06")) { Out = {10000,7500,false,false,true}; return true; }
            if (World == TEXT("P07")) { Out = {8000,9500,false,false,false,true}; return true; }
            if (World == TEXT("P08")) { Out = {11000,8000,false,false,false,false,true}; return true; }
            if (World == TEXT("P09")) { Out = {9500,10500,false,false,false,false,false,true}; return true; }
            if (World == TEXT("P10")) { Out = {12000,7000,false,false,false,false,false,false,true}; return true; }
            if (World == TEXT("P11")) { Out = {12500,9000,false,false,false,false,false,false,false,true}; return true; }
            if (World == TEXT("P12")) { Out = {11500,11500,false,false,false,false,false,false,false,false,true}; return true; }
            return false;
        }
        // Full-width heat strips on two straights, away from grid and corners.
        TArray<FBox> HeatZones() const
        {
            if (!bVolcanic) return {};
            return {
                FBox(FVector(Width-600,Height*0.52,0),FVector(Width+600,Height*0.70,300)),
                FBox(FVector(Width*0.25,Height-600,0),FVector(Width*0.42,Height+600,300))
            };
        }
        TArray<FBox> WaterZones() const
        {
            if (!bAquatic) return {};
            // Index 0 shallow, index 1 deep; full corridor width.
            return {
                FBox(FVector(Width-650,Height*0.15,0),FVector(Width+650,Height*0.72,300)),
                FBox(FVector(Width*0.20,Height-650,0),FVector(Width*0.78,Height+650,300))
            };
        }
        int32 WaterDepthAt(const FVector& Position) const
        {
            if (Position.ContainsNaN()) return 0;
            const auto Zones=WaterZones();
            for (int32 I=0; I<Zones.Num(); ++I)
                if (Zones[I].IsInsideOrOn(Position)) return I+1;
            return 0;
        }
        TArray<FBox> WindZones() const
        {
            if (!bWindy) return {};
            return {
                FBox(FVector(Width*0.35,-650,0),FVector(Width*0.80,650,300)),
                FBox(FVector(Width-650,Height*0.22,0),FVector(Width+650,Height*0.75,300))
            };
        }
        TArray<FBox> CorrosionZones() const
        {
            if (!bCorrosive) return {};
            // Acid pool and airborne corrosive mist, respectively.
            return {
                FBox(FVector(Width-650,Height*0.18,0),FVector(Width+650,Height*0.55,180)),
                FBox(FVector(Width*0.25,Height-650,0),FVector(Width*0.70,Height+650,450))
            };
        }
        TArray<FBox> GravityZones() const
        {
            if (!bGravity) return {};
            // High-gravity and low-gravity strips, away from grid.
            return {
                FBox(FVector(Width*0.35,-650,0),FVector(Width*0.78,650,450)),
                FBox(FVector(Width*0.20,Height-650,0),FVector(Width*0.70,Height+650,450))
            };
        }
        double GravityAt(const FVector& Position) const
        {
            if (Position.ContainsNaN()) return 1;
            const auto Zones=GravityZones();
            if (Zones.Num()==2)
            {
                if (Zones[0].IsInsideOrOn(Position)) return 2.5;
                if (Zones[1].IsInsideOrOn(Position)) return 0.35;
            }
            return 1;
        }
        TArray<FBox> OrganicZones() const
        {
            if (!bOrganic) return {};
            return {
                FBox(FVector(Width-650,Height*0.18,0),FVector(Width+650,Height*0.65,180)),
                FBox(FVector(Width*0.23,Height-650,0),FVector(Width*0.75,Height+650,450))
            };
        }
        int32 OrganicZoneAt(const FVector& Position) const
        {
            if (Position.ContainsNaN()) return 0;
            const auto Zones=OrganicZones();
            for (int32 I=0; I<Zones.Num(); ++I)
                if (Zones[I].IsInsideOrOn(Position)) return I+1;
            return 0;
        }
        TArray<FBox> RootObstacles() const
        {
            if (!bOrganic) return {};
            // Alternating side obstacles leave a traversable central corridor.
            return {
                FBox(FVector(Width*0.42,-650,0),FVector(Width*0.42+180,-350,90)),
                FBox(FVector(Width*0.72,350,0),FVector(Width*0.72+180,650,90))
            };
        }
        TArray<FBox> GravelZones() const
        {
            if (!bCanyon) return {};
            return {FBox(FVector(Width*.3,-650,0),FVector(Width*.65,650,180)),
                FBox(FVector(Width*.2,Height-650,0),FVector(Width*.55,Height+650,180))};
        }
        bool IsGravel(const FVector& Position) const
        {
            if (Position.ContainsNaN()) return false;
            for (const auto& Zone:GravelZones()) if (Zone.IsInsideOrOn(Position)) return true;
            return false;
        }
        TArray<FBox> CanyonRocks() const
        {
            if (!bCanyon) return {};
            return {FBox(FVector(Width-650,Height*.25,0),FVector(Width-350,Height*.25+200,100)),
                FBox(FVector(Width+350,Height*.65,0),FVector(Width+650,Height*.65+200,100))};
        }
        TArray<FBox> LunarZones() const
        {
            if (!bLunar) return {};
            return {FBox(FVector(Width*.3,-650,0),FVector(Width*.75,650,500)),
                FBox(FVector(Width*.2,Height-650,0),FVector(Width*.7,Height+650,500))};
        }
        double LunarGravityAt(const FVector& Position) const
        {
            if (!bLunar || Position.ContainsNaN()) return 1;
            const auto Zones=LunarZones();
            if (Zones[0].IsInsideOrOn(Position)) return .16;
            if (Zones[1].IsInsideOrOn(Position)) return 0;
            return .35;
        }
        TArray<FBox> MeteorObstacles() const
        {
            if (!bLunar) return {};
            return {FBox(FVector(Width-650,Height*.25,0),FVector(Width-350,Height*.25+250,140)),
                FBox(FVector(Width+350,Height*.65,0),FVector(Width+650,Height*.65+250,140))};
        }
        TArray<FBox> UrbanZones() const
        {
            if (!bUrban) return {};
            // Smooth expressway and slick industrial pavement.
            return {FBox(FVector(Width*.3,-650,0),FVector(Width*.75,650,180)),
                FBox(FVector(Width-650,Height*.5,0),FVector(Width+650,Height*.8,180))};
        }
        int32 UrbanZoneAt(const FVector& Position) const
        {
            if (Position.ContainsNaN()) return 0;
            const auto Zones=UrbanZones();
            for (int32 I=0; I<Zones.Num(); ++I)
                if (Zones[I].IsInsideOrOn(Position)) return I+1;
            return 0;
        }
        TArray<FBox> UrbanBarriers() const
        {
            if (!bUrban) return {};
            // Symmetric narrowed corridor; leave centreline and gates clear.
            return {FBox(FVector(Width*.30,Height-650,0),FVector(Width*.45,Height-430,450)),
                FBox(FVector(Width*.30,Height+430,0),FVector(Width*.45,Height+650,450)),
                FBox(FVector(-650,Height*.25,0),FVector(-430,Height*.40,450)),
                FBox(FVector(430,Height*.25,0),FVector(650,Height*.40,450))};
        }
        TArray<FBox> BlockingObstacles() const
        {
            auto Result=RootObstacles();
            Result.Append(CanyonRocks());
            Result.Append(MeteorObstacles());
            Result.Append(UrbanBarriers());
            return Result;
        }
        // Keep the entire fixture hull inside the road and away from blockers.
        bool IsClearRoadPosition(const FVector& P,double Clearance=110) const
        {
            if (P.ContainsNaN() || !FMath::IsFinite(Clearance) || Clearance<0 || Clearance>=650) return false;
            const double Edge=650-Clearance;
            if (P.X < -Edge || P.X > Width+Edge || P.Y < -Edge || P.Y > Height+Edge) return false;
            if (P.X>Edge && P.X<Width-Edge && P.Y>Edge && P.Y<Height-Edge) return false;
            for (const auto& Box:BlockingObstacles())
                if (Box.ExpandBy(Clearance).IsInsideOrOn(P)) return false;
            return true;
        }
        FTrackDefinition MakeTrackDefinition() const
        {
            FTrackDefinition D;
            D.Initialize({FVector(0,0,120),FVector(Width,0,120),FVector(Width,Height,120),FVector(0,Height,120)},
                {650,650,650,650},{2000,Width+.4*Height,Width+Height+.4*Width,2*Width+Height+.4*Height});
            return D;
        }
        TArray<FRaceGateGeometry> Gates() const { return MakeTrackDefinition().Gates(); }
        FVector Corner(int32 Index, double Lane) const
        {
            const FVector Corners[] = {FVector(Width+Lane,-Lane,120),
                FVector(Width+Lane,Height+Lane,120),FVector(-Lane,Height+Lane,120),
                FVector(-Lane,-Lane,120)};
            return Corners[((Index%4)+4)%4];
        }
    };
}
