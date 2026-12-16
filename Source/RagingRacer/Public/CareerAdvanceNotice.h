#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    // A race may qualify a new world only after durable settlement.
    // The final qualification completes the career rather than unlocking P13.
    inline FString NewlyUnlockedWorld(int32 Before,int32 After,bool Saved)
    {
        if(!Saved||Before<0||Before>=11||After!=Before+1)return {};
        return FString::Printf(TEXT("P%02d"),After+1);
    }
    inline bool NewlyCompletedCareer(int32 Before,int32 After,bool Saved)
    {return Saved&&Before==11&&After==12;}
}
