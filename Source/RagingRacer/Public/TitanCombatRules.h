#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    inline constexpr double TitanRocketDamage=48;
    inline constexpr double TitanRocketSpeed=2800;
    inline constexpr double TitanMineDamage=20;
    inline constexpr double TitanMineDuration=3;
    class FGravityImpairment
    {
        double Remaining=0;
    public:
        double GetRemaining() const { return Remaining > UE_SMALL_NUMBER ? Remaining : 0.0; }
        void Clear(){Remaining=0;}
        bool IsActive() const {return Remaining>UE_SMALL_NUMBER;}
        void Apply(double Seconds)
        {
            if (FMath::IsFinite(Seconds) && Seconds>0)
                Remaining=FMath::Max(Remaining,FMath::Min(Seconds,3.0));
        }
        void Advance(double Seconds)
        {
            if (FMath::IsFinite(Seconds) && Seconds>0) Remaining=FMath::Max(0.0,Remaining-Seconds);
        }
        double Gravity(double Local,bool bAnchor) const
        {
            return IsActive() && !bAnchor ? FMath::Max(Local,2.5) : Local;
        }
    };
}
