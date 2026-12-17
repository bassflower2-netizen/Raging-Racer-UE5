#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    inline constexpr double AcidImpactDamage=18;
    inline constexpr double AcidProjectileRate=6;
    inline constexpr double AcidTrapRate=8;
    inline constexpr double AcidDuration=3;
    class FAcidStatus
    {
        double Remaining=0, Rate=0;
    public:
        double GetRemaining() const { return Remaining > UE_SMALL_NUMBER ? Remaining : 0.0; }
        void Clear(){ Remaining=0; Rate=0; }
        bool IsActive() const { return Remaining>UE_SMALL_NUMBER; }
        // Latest valid exposure replaces the old rate and duration; no stacking.
        bool Apply(double Seconds,double DamageRate)
        {
            if (!FMath::IsFinite(Seconds) || Seconds<=0 || !FMath::IsFinite(DamageRate) || DamageRate<=0 || DamageRate>100) return false;
            Remaining=FMath::Min(Seconds,4.0); Rate=DamageRate; return true;
        }
        double Advance(double Dt)
        {
            if (!IsActive() || !FMath::IsFinite(Dt) || Dt<=0 || Dt>0.05) return 0;
            const double Active=FMath::Min(Dt,Remaining);
            Remaining-=Active;
            return Active*Rate;
        }
        double SpeedMultiplier() const { return IsActive()?0.8:1.0; }
    };
}
