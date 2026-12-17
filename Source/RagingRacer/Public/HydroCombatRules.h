#pragma once
#include "ArcadeDriveState.h"
#include "VehicleEffectState.h"
namespace RagingRacer
{
    inline constexpr double HydroJetSpeedMultiplier=1.3;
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
    // The rival controller encodes its target speed as a fraction of the
    // current speed cap. A high cap can produce low throttle even when the
    // vehicle needs to accelerate significantly on a clear water straight.
    inline bool ShouldUseRivalHydroJet(const FArcadeDriveInput& Command,int32 Depth,
        double ForwardSpeed,double SpeedCap,double ForwardClearance,bool bAllowAcceleration)
    {
        if(!bAllowAcceleration || (Depth!=1 && Depth!=2) ||
            !FMath::IsFinite(ForwardSpeed) || ForwardSpeed<=100. ||
            !FMath::IsFinite(SpeedCap) || SpeedCap<=0. ||
            !FMath::IsFinite(ForwardClearance) || ForwardClearance<=1800. ||
            !FMath::IsFinite(Command.Throttle) || Command.Throttle<=0. || Command.Throttle>1. ||
            !FMath::IsFinite(Command.Steering) || FMath::Abs(Command.Steering)>=.15 ||
            Command.Brake!=0.)return false;

        constexpr double MinSpeedDeficit=150.; // cm/s, provisional AI tuning
        return Command.Throttle*SpeedCap-ForwardSpeed>=MinSpeedDeficit;
    }
    inline FArcadeDriveTuning ApplyHydroJet(FArcadeDriveTuning Tuning,int32 Depth,bool bActive)
    {
        if (bActive && (Depth==1 || Depth==2))
        {
            Tuning.Acceleration*=1.8;
            Tuning.MaxSpeed*=HydroJetSpeedMultiplier;
        }
        return Tuning;
    }
}
