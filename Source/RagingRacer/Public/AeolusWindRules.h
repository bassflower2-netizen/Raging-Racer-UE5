#pragma once
#include "GreyboxCourse.h"
#include "DefinedEnvironmentZones.h"

namespace RagingRacer
{
    // Defined course wind is perpendicular to the authored zone tangent.
    // The deterministic strength uses active race time, never wall time.
    inline FVector DefinedWindAcceleration(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FVector& Position,double Time,double Exposure)
    {
        if(Position.ContainsNaN() || !FMath::IsFinite(Time) || Time<0 ||
            !FMath::IsFinite(Exposure) || Exposure<0 || Exposure>2)return FVector::ZeroVector;
        const auto* Zone=FindDefinedZone(D,Road,Zones,Position);
        if(!Zone || Zone->Kind!=EDefinedZoneKind::Wind ||
            (Zone->WindSide!=1 && Zone->WindSide!=-1))return FVector::ZeroVector;
        FVector P,Forward;
        double Width=0;
        if(!D.Sample((Zone->Start+Zone->End)*.5,P,Forward,Width))return FVector::ZeroVector;
        const double Gust=500.0+350.0*FMath::Sin(Time*2.0);
        return FVector::CrossProduct(FVector::UpVector,Forward)*(Gust*Exposure*Zone->WindSide);
    }

    // Deterministic planar gusts in track coordinates. Time is active race time.
    inline FVector WindAcceleration(const FGreyboxCourse& Course,const FVector& Position,double Time,double Exposure)
    {
        if (!Course.bWindy || Position.ContainsNaN() || !FMath::IsFinite(Time) || Time<0 ||
            !FMath::IsFinite(Exposure) || Exposure<0 || Exposure>2) return FVector::ZeroVector;
        const auto Zones=Course.WindZones();
        const double Gust=500.0+350.0*FMath::Sin(Time*2.0);
        if (Zones.Num()==2)
        {
            if (Zones[0].IsInsideOrOn(Position)) return FVector(0,Gust*Exposure,0);
            if (Zones[1].IsInsideOrOn(Position)) return FVector(-Gust*Exposure,0,0);
        }
        return FVector::ZeroVector;
    }
}
