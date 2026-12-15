#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    enum class EActionHUDStatus : uint8 { Inactive, Disabled, Empty, Cooling, Available };
    struct FCombatHUDReadout
    {
        static double Fraction(double Value,double Maximum)
        {
            if(!FMath::IsFinite(Value)||!FMath::IsFinite(Maximum)||Maximum<=0)return 0;
            return FMath::Clamp(Value/Maximum,0.0,1.0);
        }
        static EActionHUDStatus Status(bool bActive,bool bEMP,int32 Charges,double Remaining)
        {
            if(!bActive)return EActionHUDStatus::Inactive;
            if(bEMP)return EActionHUDStatus::Disabled;
            if(Charges<=0)return EActionHUDStatus::Empty;
            if(!FMath::IsFinite(Remaining)||Remaining>0)return EActionHUDStatus::Cooling;
            return EActionHUDStatus::Available;
        }
    };
}
