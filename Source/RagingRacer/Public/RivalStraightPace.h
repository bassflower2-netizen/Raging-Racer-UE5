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
    // Optional free-race pace. Only extend the speed target on a verified
    // straight. Look down the entire proposed corridor for live hazards.
    template<typename FBlocked>
    inline double RivalSportHorizon(bool Sport,bool ClearRoute,double Remaining,double Clearance,
        double LateralSpeed,FBlocked&& BlockedTo)
    {
        if(!Sport||!ClearRoute||!FMath::IsFinite(Remaining)||!FMath::IsFinite(Clearance)||
            !FMath::IsFinite(LateralSpeed)||FMath::Abs(LateralSpeed)>100.)return 0.;
        const double Distance=FMath::Min(3000.,FMath::Min(Remaining,Clearance));
        if(Distance<=1800.||BlockedTo(Distance))return 0.;
        return Distance;
    }
    inline double RivalSportPace(double Base,double Target,double Horizon,double Error)
    {
        if(!FMath::IsFinite(Base)||!FMath::IsFinite(Target)||!FMath::IsFinite(Horizon)||
            !FMath::IsFinite(Error)||Base<=0.||Target<=Base||Horizon<=1800.||Horizon>3000.||
            FMath::Abs(Error)>=5.)return Base;
        const double Share=(Horizon-1800.)/1200.;
        return FMath::Min(Target,Base*(1.+.45*Share));
    }
}
