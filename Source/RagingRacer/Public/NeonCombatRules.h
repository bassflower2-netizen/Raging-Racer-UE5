#pragma once
#include "ArcadeDriveState.h"
namespace RagingRacer
{
    inline constexpr double PulseBatteryDamage=11;
    inline constexpr double PulseBatteryRange=2000;
    inline constexpr double FireOilDamage=18;
    inline constexpr double FireOilRadius=250;
    inline constexpr double FireOilDuration=2.5;
    inline FArcadeDriveTuning ApplyUrbanDash(FArcadeDriveTuning Tuning)
    {
        Tuning.Acceleration*=2.0;
        Tuning.MaxSpeed*=1.25;
        return Tuning;
    }
}
