#pragma once
#include "FreezeState.h"
#include "MireCombatRules.h"
#include "HydroCombatRules.h"
#include "AcidCombatRules.h"
#include "TitanCombatRules.h"
#include "MyceliaRules.h"
#include "ZeroGCombatRules.h"

namespace RagingRacer
{
    // One set of active race timers for driving, action context and the HUD.
    struct FVehicleImpairments
    {
        FFreezeState Freeze;
        FOilSlipState OilSlip;
        FEMPState EMP;
        FAcidStatus Acid;
        FGravityImpairment GravityImpairment;
        FSporeStatus Spores;
        FAdhesionStatus Adhesion;

        bool HasNonSporeMovementImpairment() const
        {
            return Freeze.IsActive() || OilSlip.GetRemaining()>0 || Acid.IsActive() ||
                GravityImpairment.IsActive() || Adhesion.IsActive();
        }
        bool HasMovementImpairment() const
        {
            return HasNonSporeMovementImpairment() || Spores.IsActive();
        }
        // AI choice only: continuous environmental spores are reapplied on
        // the next simulation step. Wait until leaving the zone if those
        // spores are the sole impairment. Player action context is unchanged.
        bool HasRivalPurgeOpportunity(bool ContinuousSporeExposure) const
        {
            return HasNonSporeMovementImpairment() || (Spores.IsActive() && !ContinuousSporeExposure);
        }
        void ClearMovement()
        {
            Freeze.Clear();
            OilSlip.Clear();
            Acid.Clear();
            GravityImpairment.Clear();
            Spores.Clear();
            Adhesion.Clear();
        }
        void Clear()
        {
            ClearMovement();
            EMP.Clear();
        }
        void Advance(double Seconds)
        {
            // Acid advances separately after movement and finish adjudication.
            Freeze.Advance(Seconds);
            OilSlip.Advance(Seconds);
            EMP.Advance(Seconds);
            GravityImpairment.Advance(Seconds);
            Spores.Advance(Seconds);
            Adhesion.Advance(Seconds);
        }
        void ApplyToDrive(FArcadeDriveTuning& Tuning) const
        {
            Tuning.MaxSpeed *= Freeze.GetSpeedMultiplier();
            Tuning.Acceleration *= Freeze.GetSpeedMultiplier();
            Tuning.Grip *= OilSlip.GripMultiplier()*Spores.GripMultiplier();
            Tuning.Acceleration *= Spores.AccelerationMultiplier();
            Tuning.MaxSpeed *= Acid.SpeedMultiplier();
            Tuning.Acceleration *= Acid.SpeedMultiplier()*Adhesion.SpeedMultiplier();
            Tuning.MaxSpeed *= Adhesion.SpeedMultiplier();
        }
    };
}
