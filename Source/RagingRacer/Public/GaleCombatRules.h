#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    // Provisional arcade lift above the continuous greybox deck.
    inline constexpr double GaleLiftHeight=200;
    inline constexpr double GaleDeckZ=120;
    inline constexpr double GaleLiftRate=600;
    inline constexpr double GalePlasmaDamage=9;
    inline constexpr double GalePlasmaSpeed=5200;
    inline constexpr double GalePlasmaRadius=12;
    inline constexpr double GaleNailDamage=16;
    inline constexpr double GaleNailSpeed=4600;
    inline constexpr int32 GaleBurstShots=4;
    inline constexpr double GaleBurstInterval=0.075;
    inline double GaleVerticalDelta(double Z,bool bLift,double Dt)
    {
        if (!FMath::IsFinite(Z) || !FMath::IsFinite(Dt) || Dt<=0 || Dt>0.05) return 0;
        const double Target=GaleDeckZ+(bLift?GaleLiftHeight:0);
        return FMath::Clamp(Target-Z,-GaleLiftRate*Dt,GaleLiftRate*Dt);
    }
    // Constant-speed prediction for the rival sweep planner. The actual
    // motion remains the authority and can still be interrupted by impacts.
    struct FGaleLiftPlan
    {
        double RiseDistance=0.;
        double HoldEndDistance=0.;
        double LandingDistance=0.;
    };
    inline bool PlanGaleLift(double Z,double Speed,double Clearance,double ActiveSeconds,FGaleLiftPlan& Out)
    {
        Out={};
        if(!FMath::IsFinite(Z)||!FMath::IsFinite(Speed)||Speed<=0.||
            !FMath::IsFinite(Clearance)||Clearance<=0.||
            !FMath::IsFinite(ActiveSeconds)||ActiveSeconds<=0.)return false;
        const double Rise=Speed*FMath::Abs(GaleDeckZ+GaleLiftHeight-Z)/GaleLiftRate;
        const double Hold=Speed*ActiveSeconds;
        const double Landing=Hold+Speed*GaleLiftHeight/GaleLiftRate;
        if(!FMath::IsFinite(Rise)||!FMath::IsFinite(Hold)||!FMath::IsFinite(Landing) ||
            Rise>Clearance||Clearance>=Hold)return false;
        Out={Rise,Hold,Landing};
        return true;
    }
    class FGaleBurst
    {
        int32 Pending=0;
        double UntilNext=0;
    public:
        void Clear(){ Pending=0; UntilNext=0; }
        bool IsActive() const { return Pending>0; }
        double SecondsUntilNext() const { return IsActive()?UntilNext:0.; }
        bool Start()
        {
            if (IsActive()) return false;
            Pending=GaleBurstShots-1;
            UntilNext=GaleBurstInterval;
            return true;
        }
        bool Advance(double Dt)
        {
            if (!IsActive() || !FMath::IsFinite(Dt) || Dt<=0 || Dt>0.05) return false;
            UntilNext-=Dt;
            if (UntilNext>UE_SMALL_NUMBER) return false;
            --Pending;
            UntilNext+=GaleBurstInterval;
            return true;
        }
    };
}
