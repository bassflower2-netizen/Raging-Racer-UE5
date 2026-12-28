#pragma once
#include "PrototypeCombatGeometry.h"

namespace RagingRacer
{
    // A confirmed forecast contains no shooter position or identity. Keep
    // the incoming side in world space so the HUD can project either camera.
    struct FIncomingProjectile
    {
        FVector IncomingSide=FVector::ZeroVector;
        double ContactSeconds=-1.;
        EDamageKind Kind=EDamageKind::Projectile;
        EHitDirection Direction=EHitDirection::Unknown;
        bool Guided=false;

        bool IsVisible() const
        {
            return ContactSeconds>=0.&&ContactSeconds<=IncomingProjectileHorizon&&
                !IncomingSide.ContainsNaN()&&!IncomingSide.IsNearlyZero();
        }

        template<typename FSegmentClear>
        bool Consider(const FProjectileThreatPath& Path,const FVector& Heading,EDamageKind DamageKind,
            bool LockedHere,FSegmentClear&& Clear)
        {
            if(Path.Count<0||Path.Count>GuidedForecastSteps||!FMath::IsFinite(Path.ContactSeconds)||
                Path.ContactSeconds<0.||Path.ContactSeconds>IncomingProjectileHorizon||
                Path.ImpactForward.ContainsNaN()||Heading.ContainsNaN()||
                (IsVisible()&&ContactSeconds<=Path.ContactSeconds))return false;
            const FVector Side=(Path.ImpactForward*-1.).GetSafeNormal2D();
            if(Side.IsNearlyZero()||Heading.IsNearlyZero()||Path.Points[0].ContainsNaN())return false;
            for(int32 I=0;I<Path.Count;++I)
                if(Path.Points[I+1].ContainsNaN()||!Clear(Path.Points[I],Path.Points[I+1]))return false;
            IncomingSide=Side;
            ContactSeconds=Path.ContactSeconds;
            Kind=DamageKind;
            Direction=ClassifyImpact(FVector::DotProduct(Heading,Path.ImpactForward*-1.));
            Guided=LockedHere;
            return true;
        }
    };
    // Bound the HUD work independently of projectile count. Retain the earliest
    // unobstructed impact in each 45-degree sector, using the final approach
    // of guided shots. These buckets never affect combat or automatic defense.
    struct FIncomingVolley
    {
        static constexpr int32 SectorCount=8;
        FIncomingProjectile Sectors[SectorCount]{};

        template<typename FSegmentClear>
        bool Consider(const FProjectileThreatPath& Path,const FVector& Heading,EDamageKind Kind,
            bool LockedHere,FSegmentClear&& Clear)
        {
            if(Path.ImpactForward.ContainsNaN()||Path.ImpactForward.IsNearlyZero())return false;
            const double Angle=FMath::RadiansToDegrees(FMath::Atan2(Path.ImpactForward.Y,Path.ImpactForward.X));
            const int32 Sector=(FMath::FloorToInt((Angle+22.5)/45.)+SectorCount)%SectorCount;
            return Sectors[Sector].Consider(Path,Heading,Kind,LockedHere,Clear);
        }

        void Reset()
        {
            for(auto& Shot:Sectors)Shot=FIncomingProjectile{};
        }

        bool HasThreat() const
        {
            for(const auto& Shot:Sectors)if(Shot.IsVisible())return true;
            return false;
        }

        // Project before comparing angles. In a tilted camera, different
        // world directions can put two chevrons on top of each other.
        template<typename FProject>
        int32 Select(const FVector& Center,FProject&& Project,int32 (&Indices)[2],FVector (&Points)[2]) const
        {
            if(Center.ContainsNaN())return 0;
            FVector Screen[SectorCount],Axis[SectorCount];
            bool Visible[SectorCount]={};
            int32 First=-1;
            for(int32 I=0;I<SectorCount;++I)
            {
                const auto& Shot=Sectors[I];
                if(!Shot.IsVisible()||!Project(Shot.IncomingSide,Screen[I])||Screen[I].ContainsNaN())continue;
                Axis[I]=(Screen[I]-Center).GetSafeNormal2D();
                if(Axis[I].ContainsNaN()||Axis[I].IsNearlyZero())continue;
                Visible[I]=true;
                if(First<0||Shot.ContactSeconds<Sectors[First].ContactSeconds)First=I;
            }
            if(First<0)return 0;
            Indices[0]=First;
            Points[0]=Screen[First];
            int32 Second=-1;
            for(int32 I=0;I<SectorCount;++I)
            {
                if(!Visible[I]||I==First||FVector::DotProduct(Axis[I],Axis[First])>.75)continue;
                if(Second<0||Sectors[I].ContactSeconds<Sectors[Second].ContactSeconds)Second=I;
            }
            if(Second<0)return 1;
            Indices[1]=Second;
            Points[1]=Screen[Second];
            return 2;
        }
    };

    struct FIncomingMarker
    {
        FVector Tip,Left,Right,LockOffset;
    };

    // Both screen points must be projected with the same camera. The tip
    // faces the player, and the wings remain outside the name and health tag.
    inline bool MakeIncomingMarker(const FVector& Center,const FVector& Source,double Scale,
        double ContactSeconds,FIncomingMarker& Out)
    {
        if(Center.ContainsNaN()||Source.ContainsNaN()||!FMath::IsFinite(Scale)||Scale<=0.||
            !FMath::IsFinite(ContactSeconds)||ContactSeconds<0.||ContactSeconds>IncomingProjectileHorizon)return false;
        const FVector Axis=(Source-Center).GetSafeNormal2D();
        if(Axis.IsNearlyZero()||Axis.ContainsNaN())return false;
        const FVector Cross(-Axis.Y,Axis.X,0.);
        const double Size=FMath::Max(.65,Scale);
        const FVector Tip=Center+Axis*((72.+20.*ContactSeconds/IncomingProjectileHorizon)*Size);
        const FVector Back=Tip+Axis*(11.*Size);
        Out={Tip,Back+Cross*(13.*Size),Back-Cross*(13.*Size),Axis*(9.*Size)};
        return !Out.Tip.ContainsNaN()&&!Out.Left.ContainsNaN()&&!Out.Right.ContainsNaN();
    }
}
