#pragma once
#include "DriverCatalog.h"
namespace RagingRacer
{
    // Provisional decision preferences only; never modify the approved driver stats.
    struct FDriverTactics
    {
        double Pace=1.0;
        double BrakeMargin=1.0;
        double AttackHealth=0.0;
        double RearRange=1000;
        int32 RearReserve=0;
    };
    inline FDriverTactics ResolveDriverTactics(const FString& Id)
    {
        // Deliberate qualitative interpretations of the canonical biographies.
        if(Id==TEXT("D01")) return {1.06,1.0,.15,850,1};
        if(Id==TEXT("D02")) return {.96,1.2,.30,850,1};
        if(Id==TEXT("D03")) return {.90,1.15,.10,1000,0};
        if(Id==TEXT("D04")) return {1.0,1.1,.10,950,0};
        if(Id==TEXT("D05")) return {1.10,1.0,.25,750,1};
        if(Id==TEXT("D06")) return {1.14,1.0,.25,700,1};
        if(Id==TEXT("D07")) return {1.0,1.0,.05,1000,0};
        if(Id==TEXT("D08")) return {.90,1.25,0,950,0};
        if(Id==TEXT("D09")) return {1.02,1.1,.20,1000,0};
        if(Id==TEXT("D10")) return {1.10,1.0,.05,850,0};
        if(Id==TEXT("D11")) return {1.04,1.15,.30,800,1};
        if(Id==TEXT("D12")) return {1.08,1.0,.10,900,0};
        return {};
    }
    // AI decision preferences, not extra driver stats. Aggressive drivers
    // use the existing minimum safety bounds; cautious ones add margins.
    struct FDriverRacePreferences
    {
        double PassClosing=150;
        double PassHorizon=2400;
        double RepairWeight=1;
        double RechargeWeight=1;
    };
    inline FDriverRacePreferences ResolveDriverRacePreferences(const FString& Id)
    {
        if(Id==TEXT("D01"))return {155,2400,1.05,1.00};
        if(Id==TEXT("D02"))return {190,2600,1.10,1.10};
        if(Id==TEXT("D03"))return {205,2650,1.05,1.15};
        if(Id==TEXT("D04"))return {175,2500,1.00,1.15};
        if(Id==TEXT("D05"))return {155,2450,1.15,.95};
        if(Id==TEXT("D06"))return {150,2400,1.10,.95};
        if(Id==TEXT("D07"))return {180,2500,1.00,1.10};
        if(Id==TEXT("D08"))return {220,2700,1.10,1.05};
        if(Id==TEXT("D09"))return {165,2450,1.05,1.10};
        if(Id==TEXT("D10"))return {150,2400,.95,1.10};
        if(Id==TEXT("D11"))return {195,2600,1.15,1.05};
        if(Id==TEXT("D12"))return {150,2450,1.00,1.05};
        return {};
    }
    inline FDriverRacePreferences AdaptDriverPassing(FDriverRacePreferences P,int32 Rank,int32 CompletedLaps,int32 TotalLaps,double Health)
    {
        if(Rank>1 && TotalLaps>0 && CompletedLaps==TotalLaps-1 &&
            FMath::IsFinite(Health)&&Health>.40&&Health<=1. &&
            FMath::IsFinite(P.PassClosing)&&FMath::IsFinite(P.PassHorizon))
        {
            P.PassClosing=FMath::Max(150.,P.PassClosing-20.);
            P.PassHorizon=FMath::Max(2400.,P.PassHorizon-100.);
        }
        return P;
    }
    inline double DriverResourcePreference(const FDriverRacePreferences& P,bool Repair,double Health)
    {
        if(!FMath::IsFinite(Health)||Health<=0||Health>1)return 0;
        const double Weight=Repair?P.RepairWeight:P.RechargeWeight;
        if(!FMath::IsFinite(Weight)||Weight<=0.)return 0.;
        // Match the race strategy and pickup policy critical threshold.
        // Personality must not reduce urgent repair priority.
        return Repair&&Health<=.30?FMath::Max(1.,Weight):Weight;
    }
    inline bool ShouldAttackForward(const FDriverTactics& T,double HealthFraction,int32 Charges)
    {
        return FMath::IsFinite(HealthFraction)&&HealthFraction>0&&HealthFraction<=1.&&FMath::IsFinite(T.AttackHealth)&&
            T.AttackHealth>=0.&&T.AttackHealth<=1.&&HealthFraction>=T.AttackHealth&&Charges>0;
    }
    inline bool ShouldDeployRear(const FDriverTactics& T,double Distance,int32 Charges,bool bClosing)
    {
        return FMath::IsFinite(Distance)&&Distance>=0&&FMath::IsFinite(T.RearRange)&&T.RearRange>=0.&&
            T.RearReserve>=0&&Distance<=T.RearRange&&Charges>0&&
            (Charges>T.RearReserve||bClosing);
    }
}
