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
    // A ground probe alone does not establish a safe landing. Check the
    // complete path up to deck level and at least 5 m beyond the obstruction.
    template<typename ClearSegment>
    inline bool ClearRivalGaleRoute(const FVector& Start,const FVector& Heading,double Speed,
        double Clearance,double Duration,double StraightRemaining,ClearSegment&& Clear)
    {
        FGaleLiftPlan Plan;
        if(Start.ContainsNaN()||Heading.ContainsNaN()||FMath::Abs(Heading.Z)>.001||
            FMath::Abs(Heading.SizeSquared2D()-1.)>.001||!FMath::IsFinite(StraightRemaining)||
            !PlanGaleLift(Start.Z,Speed,Clearance,Duration,Plan))return false;
        const double ExitDistance=FMath::Max(Plan.LandingDistance,Clearance+500.);
        if(ExitDistance>StraightRemaining)return false;
        const auto Point=[&](double Distance,double Z)
        {
            FVector P=Start+Heading*Distance;
            P.Z=Z;
            return P;
        };
        const double LiftZ=GaleDeckZ+GaleLiftHeight;
        const FVector Elevated=Point(Plan.RiseDistance,LiftZ);
        const FVector HoldEnd=Point(Plan.HoldEndDistance,LiftZ);
        const FVector Landing=Point(Plan.LandingDistance,GaleDeckZ);
        return (Plan.RiseDistance<=0.||Clear(Start,Elevated))&&Clear(Elevated,HoldEnd)&&
            Clear(HoldEnd,Landing)&&(ExitDistance<=Plan.LandingDistance||Clear(Landing,Point(ExitDistance,GaleDeckZ)));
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
