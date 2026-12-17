#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    // Provisional game-only plasma and oil effects.
    struct FMirePlasmaProfile
    {
        static constexpr double Damage = 45;
        static constexpr double Speed = 2600;
        static constexpr double Radius = 35;
        static constexpr double Lifetime = 2.5;
    };
    class FOilSlipState
    {
        double Remaining = 0;
    public:
        double GetRemaining() const { return Remaining > UE_SMALL_NUMBER ? Remaining : 0.0; }
        void Clear() { Remaining = 0; }
        void Apply(double Seconds)
        {
            if (FMath::IsFinite(Seconds) && Seconds > 0)
                Remaining = FMath::Max(Remaining,FMath::Min(Seconds,3.0));
        }
        void Advance(double Seconds)
        {
            if (FMath::IsFinite(Seconds) && Seconds > 0)
                Remaining = FMath::Max(0.0,Remaining-Seconds);
        }
        double GripMultiplier() const { return Remaining > UE_SMALL_NUMBER ? 0.4 : 1.0; }
    };
}
