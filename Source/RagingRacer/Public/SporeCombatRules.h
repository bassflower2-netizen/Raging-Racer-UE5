#pragma once
#include "CoreMinimal.h"
#include "VehicleDamageRules.h"
namespace RagingRacer
{
    inline constexpr double CuttingLaserDamage=26;
    inline constexpr double CuttingLaserRange=2400;
    inline constexpr double SporeTrapDuration=2.5;
    inline constexpr double SporeTrapRadius=260;
    inline bool IsCloaked(const FVehicleEffectState& Effects)
    {
        return Effects.HasEffect(EEffectKind::TargetCloak);
    }
    inline EDamageKind TrackImpactKind(bool bRoot)
    {
        return bRoot?EDamageKind::Obstacle:EDamageKind::Collision;
    }
}
