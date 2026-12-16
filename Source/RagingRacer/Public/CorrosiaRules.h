#pragma once
#include "GreyboxCourse.h"
#include "DefinedEnvironmentZones.h"
namespace RagingRacer
{
    // Defined course retains legacy height limits and damage rates.
    inline double DefinedCorrosionRate(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& Position,double Exposure)
    {
        if(Position.ContainsNaN() || !FMath::IsFinite(Exposure) || Exposure<=0 || Exposure>2 ||
            Position.Z<0)return 0;
        const auto* Zone=FindDefinedZone(D,Road,Zones,Position);
        if(!Zone)return 0;
        if(Zone->Kind==EDefinedZoneKind::Corrosion && Position.Z<=180)return 16*Exposure;
        if(Zone->Kind==EDefinedZoneKind::CorrosiveMist && Position.Z<=450)return 6*Exposure;
        return 0;
    }
    inline double DefinedCorrosionDamage(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& Position,double Exposure,double Dt)
    {
        if(!FMath::IsFinite(Dt) || Dt<=0 || Dt>0.05)return 0;
        return DefinedCorrosionRate(D,Road,Zones,Position,Exposure)*Dt;
    }
    // Fictional arcade damage rates. Pool is stronger than airborne mist.
    inline double CorrosionRate(const FGreyboxCourse& Course,const FVector& Position,double Exposure)
    {
        if (Position.ContainsNaN() || !FMath::IsFinite(Exposure) || Exposure<=0 || Exposure>2) return 0;
        const auto Zones=Course.CorrosionZones();
        if (Zones.Num()!=2) return 0;
        if (Zones[0].IsInsideOrOn(Position)) return 16*Exposure;
        if (Zones[1].IsInsideOrOn(Position)) return 6*Exposure;
        return 0;
    }
    inline double CorrosionDamage(const FGreyboxCourse& Course,const FVector& Position,double Exposure,double Dt)
    {
        if (!FMath::IsFinite(Dt) || Dt<=0 || Dt>0.05) return 0;
        return CorrosionRate(Course,Position,Exposure)*Dt;
    }
}
