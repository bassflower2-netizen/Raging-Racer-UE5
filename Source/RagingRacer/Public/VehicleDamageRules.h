#pragma once
#include "VehicleEffectState.h"

namespace RagingRacer
{
    enum class EDamageKind : uint8
    {
        Projectile, Energy, Blast, Collision, Debris, Heat, Corrosion, Obstacle, Landing
    };
    enum class EHitDirection : uint8 { Front, Rear, Side, Unknown };
    struct FDamageEvent
    {
        double Amount = 0.0;
        EDamageKind Kind = EDamageKind::Projectile;
        EHitDirection Direction = EHitDirection::Unknown;
    };

    // Prototype modifiers, applied once to a validated fictional vehicle damage event.
    // Unknown impact direction never qualifies for directional protection.
    inline double ResolveVehicleDamage(FVehicleEffectState& Effects, const FDamageEvent& Event)
    {
        if (!FMath::IsFinite(Event.Amount) || Event.Amount <= 0.0) return 0.0;
        const bool bProjectile = Event.Kind == EDamageKind::Projectile || Event.Kind == EDamageKind::Energy;
        const bool bCollision = Event.Kind == EDamageKind::Collision;
        const bool bWeaponHit = bProjectile || Event.Kind == EDamageKind::Blast;
        if (bWeaponHit && Effects.ConsumeSingleHitGuard()) return 0.0;
        double Scale = 1.0;
        if (Effects.HasEffect(EEffectKind::RearGuard) && Event.Direction == EHitDirection::Rear) Scale = 0.5;
        if (Effects.HasEffect(EEffectKind::CollisionGuard) && (bCollision || Event.Kind == EDamageKind::Debris)) Scale = 0.5;
        if (Effects.HasEffect(EEffectKind::ThermalGuard) && (Event.Kind == EDamageKind::Heat || Event.Kind == EDamageKind::Energy)) Scale = 0.5;
        if (Effects.HasEffect(EEffectKind::LateralShield) && bWeaponHit && Event.Direction == EHitDirection::Side) Scale = 0.5;
        if (Effects.HasEffect(EEffectKind::CorrosionGuard) && (Event.Kind == EDamageKind::Corrosion || bProjectile)) Scale = 0.5;
        if (Effects.HasEffect(EEffectKind::BlastGuard) && Event.Kind == EDamageKind::Blast) Scale = 0.5;
        if (Effects.HasEffect(EEffectKind::ObstacleGuard) && Event.Kind == EDamageKind::Obstacle) Scale = 0.5;
        if (Effects.HasEffect(EEffectKind::LandingGuard) && (Event.Kind == EDamageKind::Landing || (bCollision && Event.Direction == EHitDirection::Side))) Scale = 0.5;
        if (Effects.HasEffect(EEffectKind::FrontalShield) && bProjectile && Event.Direction == EHitDirection::Front) Scale = 0.5;
        if (Effects.HasEffect(EEffectKind::SideGuard) && bCollision && Event.Direction == EHitDirection::Side) Scale = 0.5;
        // LockDisruption is intentionally not damage immunity; targeting must consume it separately.
        return Event.Amount * Scale;
    }
}
