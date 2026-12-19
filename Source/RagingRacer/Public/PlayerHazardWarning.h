#pragma once
#include "PrototypeCombatGeometry.h"

namespace RagingRacer
{
    // One presentation-only forecast for the current player. Start each
    // rendered simulation sample empty so a turn or a consumed trap clears it.
    struct FPlayerHazardWarning
    {
        static constexpr double Horizon=1.;
        FVector Position=FVector::ZeroVector;
        double ContactSeconds=-1.;

        bool IsVisible() const
        {
            return ContactSeconds>=0.&&ContactSeconds<=Horizon&&!Position.ContainsNaN();
        }
        bool IsUrgent() const { return IsVisible()&&ContactSeconds<=.35; }

        template<typename FClearPath>
        bool Consider(const FVector& Hazard,double Radius,double Age,const FVector& Player,
            const FVector& Velocity,FClearPath&& ClearPath)
        {
            double Contact=0.;
            if(!PredictHazardContactWithin(Hazard,Player,Velocity,Radius,Age,Horizon,Contact))return false;
            if(IsVisible()&&(Contact>ContactSeconds||
                (Contact==ContactSeconds&&FVector::DistSquared2D(Hazard,Player)>=FVector::DistSquared2D(Position,Player))))return false;
            // Do not reveal a trap behind a wall or mark a blocked trigger.
            const FVector Predicted=Player+Velocity*Contact;
            if(Predicted.ContainsNaN()||!ClearPath(Player)||(!Predicted.Equals(Player)&&!ClearPath(Predicted)))return false;
            Position=Hazard;
            ContactSeconds=Contact;
            return true;
        }
    };
}
