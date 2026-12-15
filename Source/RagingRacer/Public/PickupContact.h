#pragma once
#include "RaceMotionBatch.h"

namespace RagingRacer
{
    // Earliest entry into a pickup sphere, in normalized simulation-step time.
    // MotionFraction accounts for a segment shortened by a blocking collision.
    inline bool FindPickupContact(const FRacerMotion& Motion, const FVector& Center,
        double Radius, double& OutTime)
    {
        OutTime = 0;
        if (!Motion.bEligible || !Motion.bContinuous ||
            Motion.Previous.ContainsNaN() || Motion.Current.ContainsNaN() ||
            Center.ContainsNaN() || !FMath::IsFinite(Radius) || Radius <= 0 ||
            !FMath::IsFinite(Motion.MotionFraction) || Motion.MotionFraction < 0 ||
            Motion.MotionFraction > 1) return false;
        const FVector Offset = Motion.Previous - Center;
        const double C = Offset.SizeSquared() - FMath::Square(Radius);
        if (C <= 0) return true;
        const FVector Delta = Motion.Current - Motion.Previous;
        const double A = Delta.SizeSquared();
        if (A <= UE_SMALL_NUMBER || Motion.MotionFraction <= 0) return false;
        const double B = FVector::DotProduct(Offset,Delta);
        if (B >= 0) return false;
        const double D = B*B-A*C;
        if (D < 0) return false;
        const double Entry = C / (-B+FMath::Sqrt(D));
        if (!FMath::IsFinite(Entry) || Entry < 0 || Entry > 1) return false;
        OutTime = Entry*Motion.MotionFraction;
        return true;
    }
}
