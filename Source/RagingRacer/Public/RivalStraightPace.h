#pragma once
#include "HydroCombatRules.h"
#include "MagmaCombatRules.h"

namespace RagingRacer
{
    // Provisional pace advice for an already active effect. This never grants
    // charges, starts an ability or changes the chassis speed cap.
    enum class ERivalStraightBoost : uint8 { None, DuneBoost, ThermalOverdrive, HydroJet };

    inline ERivalStraightBoost RivalStraightBoost(const FString& Vehicle,bool ClearStraight,
        bool Active,int32 WaterDepth)
    {
        if(!ClearStraight||!Active)return ERivalStraightBoost::None;
        if(Vehicle==TEXT("V01"))return ERivalStraightBoost::DuneBoost;
        if(Vehicle==TEXT("V04"))return ERivalStraightBoost::ThermalOverdrive;
        if(Vehicle==TEXT("V05")&&(WaterDepth==1||WaterDepth==2))return ERivalStraightBoost::HydroJet;
        // UrbanDash keeps its normal target. Increasing it was detrimental
        // in mixed races on the final circuit.
        return ERivalStraightBoost::None;
    }

    inline double RivalStraightMultiplier(ERivalStraightBoost Boost)
    {
        switch(Boost)
        {
        case ERivalStraightBoost::DuneBoost: return DuneBoostSpeedMultiplier;
        case ERivalStraightBoost::ThermalOverdrive: return ThermalOverdriveSpeedMultiplier;
        case ERivalStraightBoost::HydroJet: return HydroJetSpeedMultiplier;
        default: return 1.;
        }
    }
}
