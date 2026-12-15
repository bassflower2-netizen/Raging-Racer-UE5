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
    inline bool ShouldAttackForward(const FDriverTactics& T,double HealthFraction,int32 Charges)
    {
        return FMath::IsFinite(HealthFraction)&&HealthFraction>0&&HealthFraction>=T.AttackHealth&&Charges>0;
    }
    inline bool ShouldDeployRear(const FDriverTactics& T,double Distance,int32 Charges,bool bClosing)
    {
        return FMath::IsFinite(Distance)&&Distance>=0&&Distance<=T.RearRange&&Charges>0&&
            (Charges>T.RearReserve||bClosing);
    }
}
