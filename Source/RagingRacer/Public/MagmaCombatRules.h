#pragma once
#include "ArcadeDriveState.h"
namespace RagingRacer
{
    // Provisional fictional arcade weapon and ability parameters.
    inline constexpr double MagmaSalvoAngles[] = {-8,0,8};
    inline constexpr double MagmaRocketDamage = 18;
    inline constexpr double MagmaMineRadius = 300;
    inline constexpr double MagmaMineDamage = 40;
    inline FArcadeDriveTuning ApplyAccelerationAbility(FArcadeDriveTuning Tuning,bool bMagma)
    {
        Tuning.Acceleration *= bMagma ? 1.65 : 1.5;
        Tuning.MaxSpeed *= bMagma ? 1.1 : 1.2;
        return Tuning;
    }
}
