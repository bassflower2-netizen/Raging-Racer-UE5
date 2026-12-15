#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    class FFreezeState
    {
        double Remaining = 0;
    public:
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
        bool IsActive() const { return Remaining > UE_SMALL_NUMBER; }
        double GetSpeedMultiplier() const { return IsActive() ? 0.55 : 1.0; }
    };
}
