#pragma once
#include "ArcadeDriveState.h"
#include "VehicleEffectState.h"
namespace RagingRacer
{
    inline constexpr double HydroPulseDamage=14;
    inline constexpr double HydroPulseRange=2200;
    inline constexpr double HydroPulseOffset=65;
    inline constexpr double EMPDuration=2.5;
    class FEMPState
    {
        double Remaining=0;
    public:
        double GetRemaining() const { return Remaining > UE_SMALL_NUMBER ? Remaining : 0.0; }
        void Clear(){ Remaining=0; }
        void Apply(double Seconds)
        {
            if (FMath::IsFinite(Seconds) && Seconds>0)
                Remaining=FMath::Max(Remaining,FMath::Min(Seconds,3.0));
        }
        void Advance(double Seconds)
        {
            if (FMath::IsFinite(Seconds) && Seconds>0)
                Remaining=FMath::Max(0.0,Remaining-Seconds);
        }
        bool IsActive() const { return Remaining>UE_SMALL_NUMBER; }
    };
    inline bool CanMaintainGuidance(const FVehicleEffectState& Effects)
    {
        return !Effects.HasEffect(EEffectKind::LockDisruption) && !Effects.HasEffect(EEffectKind::TargetCloak);
    }
    inline FArcadeDriveTuning ApplyHydroJet(FArcadeDriveTuning Tuning,int32 Depth,bool bActive)
    {
        if (bActive && (Depth==1 || Depth==2))
        {
            Tuning.Acceleration*=1.8;
            Tuning.MaxSpeed*=1.3;
        }
        return Tuning;
    }
}
