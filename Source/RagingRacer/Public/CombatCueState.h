#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    enum class ECombatCue : uint8 { Hit, Destruction, Respawn };
    struct FCombatCueState
    {
        ECombatCue Kind=ECombatCue::Hit;
        FVector Position=FVector::ZeroVector;
        double Started=-1;
        double Duration=0;
        bool Begin(ECombatCue InKind,const FVector& InPosition,double Now)
        {
            if(InPosition.ContainsNaN()||!FMath::IsFinite(Now)||Now<0)return false;
            // Rate-limit continuous damage cues; lifecycle transitions always take precedence.
            double Progress=0;
            if(InKind==ECombatCue::Hit && Sample(Now,Progress))return false;
            Kind=InKind;Position=InPosition;Started=Now;
            Duration=Kind==ECombatCue::Destruction?.8:Kind==ECombatCue::Respawn?.45:.22;
            return true;
        }
        bool Sample(double Now,double& Progress) const
        {
            if(Started<0||Duration<=0||!FMath::IsFinite(Now)||Now<Started||Now-Started>=Duration)return false;
            Progress=(Now-Started)/Duration;
            return true;
        }
        void Clear(){*this=FCombatCueState{};}
    };
}
