#pragma once
#include "GreyboxCourse.h"
#include "DefinedEnvironmentZones.h"
namespace RagingRacer
{
    // Provisional arcade environmental damage. No source or kill credit.
    inline double HeatDamageInZone(bool bInZone,double Exposure,double Dt)
    {
        if (!bInZone || !FMath::IsFinite(Exposure) || Exposure<=0 ||
            !FMath::IsFinite(Dt) || Dt<=0 || Dt>0.05) return 0;
        return 12.0*Exposure*Dt;
    }
    // Match the legacy heat volume height rather than applying damage
    // indefinitely above a painted surface.
    inline bool IsDefinedHeat(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& P)
    {
        if(P.ContainsNaN()||P.Z<0||P.Z>300)return false;
        const auto* Zone=FindDefinedZone(D,Road,Zones,P);
        return Zone&&Zone->Kind==EDefinedZoneKind::Heat;
    }
    inline double HeatDamage(const FGreyboxCourse& Course,const FVector& Position,double Exposure,double Dt)
    {
        if (Position.ContainsNaN()) return 0;
        for (const auto& Zone:Course.HeatZones())
            if (Zone.IsInsideOrOn(Position)) return HeatDamageInZone(true,Exposure,Dt);
        return 0;
    }
}
