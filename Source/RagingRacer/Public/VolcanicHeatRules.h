#pragma once
#include "GreyboxCourse.h"
namespace RagingRacer
{
    // Provisional arcade environmental damage. No source or kill credit.
    inline double HeatDamageInZone(bool bInZone,double Exposure,double Dt)
    {
        if (!bInZone || !FMath::IsFinite(Exposure) || Exposure<=0 ||
            !FMath::IsFinite(Dt) || Dt<=0 || Dt>0.05) return 0;
        return 12.0*Exposure*Dt;
    }
    inline double HeatDamage(const FGreyboxCourse& Course,const FVector& Position,double Exposure,double Dt)
    {
        if (Position.ContainsNaN()) return 0;
        for (const auto& Zone:Course.HeatZones())
            if (Zone.IsInsideOrOn(Position)) return HeatDamageInZone(true,Exposure,Dt);
        return 0;
    }
}
