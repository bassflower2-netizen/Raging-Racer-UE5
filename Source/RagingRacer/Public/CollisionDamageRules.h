#pragma once
#include "VehicleDamageRules.h"

namespace RagingRacer
{
    // Provisional arcade impact damage, cm/s. Only closing planar velocity
    // contributes; glancing contact and initial penetration do not.
    inline double CollisionDamage(const FVector& Velocity, const FVector& Normal)
    {
        if (Velocity.ContainsNaN() || Normal.ContainsNaN()) return 0;
        const FVector N=FVector(Normal.X,Normal.Y,0).GetSafeNormal();
        if (N.IsNearlyZero()) return 0;
        const double Closing=FMath::Max(0.0,-FVector::DotProduct(Velocity,N));
        return FMath::Clamp((Closing-700.0)*0.012,0.0,30.0);
    }
    inline EHitDirection CollisionDirection(const FVector& Forward, const FVector& Normal)
    {
        if (Forward.ContainsNaN() || Normal.ContainsNaN()) return EHitDirection::Unknown;
        const auto N=FVector(Normal.X,Normal.Y,0).GetSafeNormal();
        const auto F=FVector(Forward.X,Forward.Y,0).GetSafeNormal();
        if (N.IsNearlyZero() || F.IsNearlyZero()) return EHitDirection::Unknown;
        const double Alignment=FVector::DotProduct(F,-N);
        return Alignment>0.5 ? EHitDirection::Front : Alignment< -0.5 ? EHitDirection::Rear : EHitDirection::Side;
    }
}
