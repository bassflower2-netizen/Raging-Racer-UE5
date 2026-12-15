#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    // Requested pace and decisions only: no change to physical vehicle limits.
    struct FRivalRaceStrategy
    {
        double Pace=1;
        double BrakeMargin=1;
        double PickupWeight=1;
        double PassHealth=.30;
    };
    inline FRivalRaceStrategy ResolveRaceStrategy(int32 Rank,int32 Count,int32 CompletedLaps,int32 TotalLaps,double Health)
    {
        if(Rank<1||Rank>Count||Count<2||TotalLaps<1||CompletedLaps<0||CompletedLaps>=TotalLaps||
            !FMath::IsFinite(Health)) return {};
        const bool Final=CompletedLaps==TotalLaps-1;
        FRivalRaceStrategy S;
        if(Rank==1)
        {
            S.Pace=.99;
            S.BrakeMargin=1.12;
            S.PickupWeight=Final?.75:1.15;
            S.PassHealth=.40;
        }
        else if(Rank>Count/2)
        {
            S.Pace=Final?1.12:1.06;
            S.PickupWeight=Final?.65:.9;
            S.PassHealth=Final?.22:.30;
        }
        else if(Final)
        {
            S.Pace=1.06;
            S.PickupWeight=.8;
        }
        if(Health<.30)
        {
            S.Pace=FMath::Min(S.Pace,.95);
            S.BrakeMargin=FMath::Max(S.BrakeMargin,1.15);
            S.PickupWeight=1.5;
            S.PassHealth=.40;
        }
        return S;
    }
}
