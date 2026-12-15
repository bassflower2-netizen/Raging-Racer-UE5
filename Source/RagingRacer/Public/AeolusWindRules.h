#pragma once
#include "GreyboxCourse.h"

namespace RagingRacer
{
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
