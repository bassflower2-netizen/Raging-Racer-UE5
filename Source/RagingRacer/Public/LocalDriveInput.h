#pragma once
#include "ArcadeDriveState.h"

namespace RagingRacer
{
    // Normalize input devices before the shared simulation consumes them.
    inline double SafeTrigger(double Value)
    {
        return FMath::IsFinite(Value)?FMath::Clamp(Value,0.0,1.0):0.0;
    }
    inline double RescaleDeadZone(double Value,double DeadZone)
    {
        if(!FMath::IsFinite(Value))return 0;
        const double Magnitude=FMath::Abs(FMath::Clamp(Value,-1.0,1.0));
        if(Magnitude<=DeadZone)return 0;
        return (Value<0?-1.0:1.0)*(Magnitude-DeadZone)/(1.0-DeadZone);
    }
    inline FArcadeDriveInput ResolveLocalDriveInput(bool Forward,bool Reverse,bool Left,bool Right,
        double RightTrigger,double LeftTrigger,double StickX,bool Brake)
    {
        FArcadeDriveInput Input;
        // A pressed keyboard axis owns that axis, including opposite keys
        // cancelling each other. Do not silently fall back to the controller.
        Input.Throttle=(Forward||Reverse)?double(Forward)-double(Reverse):
            RescaleDeadZone(SafeTrigger(RightTrigger)-SafeTrigger(LeftTrigger),.12);
        Input.Steering=(Left||Right)?double(Right)-double(Left):RescaleDeadZone(StickX,.15);
        Input.Brake=Brake?1.0:0.0;
        return Input;
    }
}
