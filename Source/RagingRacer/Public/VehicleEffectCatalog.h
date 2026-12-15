#pragma once
#include "VehicleLoadouts.h"

namespace RagingRacer
{
    // Effect families describe fictional gameplay, not physical equipment.
    enum class EEffectKind : uint8
    {
        GuidedProjectile, PulseBeam, PlasmaProjectile, ProjectileSalvo, RotaryPlasma,
        CorrosiveProjectile, CuttingBeam, RearKineticProjectile,
        SpikeHazard, FreezeMine, OilHazard, ProximityMine, EMPMine, CorrosiveHazard,
        GravityMine, SporeHazard, AdhesiveMine, FireHazard,
        Acceleration, GripBoost, MudResistance, WaterPropulsion, VerticalLift,
        ClearSlow, GravityStability, TargetCloak, GroundedJump, AirborneReturn,
        RearGuard, SingleHitGuard, CollisionGuard, ThermalGuard, LockDisruption,
        LateralShield, CorrosionGuard, BlastGuard, ObstacleGuard, LandingGuard,
        FrontalShield, SideGuard
    };

    struct FVehicleEffectProfile
    {
        EEffectKind Kind;
        double DurationSeconds; // Zero denotes an instantaneous trigger, not hazard lifetime.
    };

    // Ordered by the canonical V01-V12 IDs and X/B/Y/A slots.
    // Durations are provisional gameplay parameters; consumers are implemented separately.
    inline constexpr FVehicleEffectProfile VehicleEffects[12][4] = {
        {{EEffectKind::GuidedProjectile,0}, {EEffectKind::SpikeHazard,0}, {EEffectKind::Acceleration,2}, {EEffectKind::RearGuard,3}},
        {{EEffectKind::PulseBeam,0}, {EEffectKind::FreezeMine,0}, {EEffectKind::GripBoost,3}, {EEffectKind::SingleHitGuard,3}},
        {{EEffectKind::PlasmaProjectile,0}, {EEffectKind::OilHazard,0}, {EEffectKind::MudResistance,4}, {EEffectKind::CollisionGuard,3}},
        {{EEffectKind::ProjectileSalvo,0}, {EEffectKind::ProximityMine,0}, {EEffectKind::Acceleration,3}, {EEffectKind::ThermalGuard,4}},
        {{EEffectKind::PulseBeam,0}, {EEffectKind::EMPMine,0}, {EEffectKind::WaterPropulsion,2}, {EEffectKind::LockDisruption,3}},
        {{EEffectKind::RotaryPlasma,0}, {EEffectKind::RearKineticProjectile,0}, {EEffectKind::VerticalLift,1}, {EEffectKind::LateralShield,3}},
        {{EEffectKind::CorrosiveProjectile,0}, {EEffectKind::CorrosiveHazard,0}, {EEffectKind::ClearSlow,0}, {EEffectKind::CorrosionGuard,4}},
        {{EEffectKind::GuidedProjectile,0}, {EEffectKind::GravityMine,0}, {EEffectKind::GravityStability,4}, {EEffectKind::BlastGuard,3}},
        {{EEffectKind::CuttingBeam,0}, {EEffectKind::SporeHazard,0}, {EEffectKind::TargetCloak,3}, {EEffectKind::ObstacleGuard,3}},
        {{EEffectKind::ProjectileSalvo,0}, {EEffectKind::SpikeHazard,0}, {EEffectKind::GroundedJump,0}, {EEffectKind::LandingGuard,3}},
        {{EEffectKind::PlasmaProjectile,0}, {EEffectKind::AdhesiveMine,0}, {EEffectKind::AirborneReturn,0}, {EEffectKind::FrontalShield,3}},
        {{EEffectKind::PulseBeam,0}, {EEffectKind::FireHazard,0}, {EEffectKind::Acceleration,1.5}, {EEffectKind::SideGuard,3}}
    };

    inline const FVehicleEffectProfile* FindEffect(const FString& VehicleId, EActionSlot Slot)
    {
        const uint8 S = static_cast<uint8>(Slot);
        if (S >= static_cast<uint8>(EActionSlot::Count)) return nullptr;
        const FVehicleLoadout* Loadout = FindLoadout(VehicleId);
        if (!Loadout) return nullptr;
        const auto Index = Loadout - VehicleLoadouts;
        return &VehicleEffects[Index][S];
    }

    struct FEffectContext
    {
        bool bGrounded = true;
        bool bInWater = false;
        bool bHasMovementImpairment = false;
    };

    inline bool CanTriggerEffect(const FVehicleEffectProfile& Profile, const FEffectContext& Context)
    {
        switch (Profile.Kind)
        {
            case EEffectKind::GroundedJump: return Context.bGrounded;
            case EEffectKind::AirborneReturn: return !Context.bGrounded;
            case EEffectKind::WaterPropulsion: return Context.bInWater;
            case EEffectKind::ClearSlow: return Context.bHasMovementImpairment;
            default: return true;
        }
    }
}
