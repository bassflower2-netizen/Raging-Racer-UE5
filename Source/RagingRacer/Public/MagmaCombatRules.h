#pragma once
#include "ArcadeDriveState.h"
namespace RagingRacer
{
    // Provisional fictional arcade weapon and ability parameters.
    inline constexpr double MagmaSalvoAngles[] = {-8,0,8};
    inline constexpr double MagmaRocketDamage = 18;
    inline constexpr double MagmaMineRadius = 300;
    inline constexpr double MagmaMineDamage = 40;
    inline constexpr double DuneBoostSpeedMultiplier=1.2;
    inline constexpr double ThermalOverdriveSpeedMultiplier=1.1;
    inline FArcadeDriveTuning ApplyAccelerationAbility(FArcadeDriveTuning Tuning,bool bMagma)
    {
        Tuning.Acceleration *= bMagma ? 1.65 : 1.5;
        Tuning.MaxSpeed *= bMagma ? ThermalOverdriveSpeedMultiplier : DuneBoostSpeedMultiplier;
        return Tuning;
    }
}
