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
