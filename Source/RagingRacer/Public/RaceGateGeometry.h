#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    // Vertical rectangular gate, planar forward normal, UE centimetres.
    struct FRaceGateGeometry
    {
        FVector Center = FVector::ZeroVector;
        FVector Forward = FVector::ForwardVector;
        double HalfWidth = 500;
        double HalfHeight = 200;

        bool IsValid() const
        {
            return !Center.ContainsNaN() && !Forward.ContainsNaN()
                && FMath::Abs(Forward.Z) <= 1.e-6
                && FMath::Abs(Forward.SizeSquared() - 1.0) <= 1.e-6
                && FMath::IsFinite(HalfWidth) && HalfWidth > 0
                && FMath::IsFinite(HalfHeight) && HalfHeight > 0;
        }

        bool Sweep(const FVector& Previous, const FVector& Current,
                   bool bContinuousMovement, double& OutAlpha) const
        {
            if (!bContinuousMovement || !IsValid() || Previous.ContainsNaN() || Current.ContainsNaN())
                return false;
            const double A = FVector::DotProduct(Previous - Center, Forward);
            const double B = FVector::DotProduct(Current - Center, Forward);
            // Strict negative-to-nonnegative crossing avoids duplicate events on the plane.
            if (!FMath::IsFinite(A) || !FMath::IsFinite(B) || A >= 0 || B < 0 ||
                !FMath::IsFinite(B - A)) return false;
            const double Alpha = -A / (B - A);
            const FVector Offset = FMath::Lerp(Previous, Current, Alpha) - Center;
            const FVector Right = FVector::CrossProduct(FVector::UpVector, Forward);
            if (Offset.ContainsNaN() || FMath::Abs(FVector::DotProduct(Offset, Right)) > HalfWidth ||
                FMath::Abs(Offset.Z) > HalfHeight) return false;
            OutAlpha = Alpha;
            return true;
        }
    };
}
