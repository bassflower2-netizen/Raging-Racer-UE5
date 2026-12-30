#pragma once
#include "WorldDriveTuning.h"
namespace RagingRacer
{
    inline FWorldDriveProfile ApplyGravelSurface(FWorldDriveProfile Surface,bool bGravel)
    {
        if (!bGravel) return Surface;
        const double E=FMath::Clamp(Surface.GravelExposure,0.0,1.0);
        Surface.Grip*=1-0.4*E;
        Surface.Brake*=1-0.25*E;
        Surface.Acceleration*=1-0.2*E;
        Surface.Coast*=1+0.3*E;
        return Surface;
    }
    // Independent bounded flight state, with a deck-relative maximum of 250 cm.
    // The coordinator must commit movement using swept collision results.
    class FArcadeJump
    {
        double Height=0, Velocity=0;
        bool bAirborne=false;
    public:
        void Clear(){Height=0; Velocity=0; bAirborne=false;}
        bool IsAirborne() const{return bAirborne;}
        double GetHeight() const{return Height;}
        bool Start(double Speed=650)
        {
            if (bAirborne || !FMath::IsFinite(Speed) || Speed<=0 || Speed>700) return false;
            Velocity=Speed; bAirborne=true; return true;
        }
        // Respawn restores the exact destruction transform; resume descent afterwards.
        void RestoreAtHeight(double ActualHeight)
        {
            Clear();
            if (!FMath::IsFinite(ActualHeight) || ActualHeight<=0.5) return;
            Height=FMath::Clamp(ActualHeight,0.0,250.0);
            bAirborne=true;
        }
        void Reconcile(double ActualHeight,bool bBlocked)
        {
            if (!FMath::IsFinite(ActualHeight)) {Clear(); return;}
            Height=FMath::Clamp(ActualHeight,0.0,250.0);
            if (Height>0.5)
            {
                bAirborne=true;
                if (bBlocked) Velocity=FMath::Min(0.0,Velocity);
            }
            else if (bBlocked || !bAirborne) Clear();
        }
        double Advance(double Dt,double& LandingSpeed,double GravityScale=1,bool bReturn=false)
        {
            LandingSpeed=0;
            if (!bAirborne || !FMath::IsFinite(Dt) || Dt<=0 || Dt>0.05 || !FMath::IsFinite(GravityScale) || GravityScale<0 || GravityScale>3) return 0;
            const double Old=Height;
            // A small deck attraction keeps even zero-g fixture flights bounded.
            const double Down=bReturn?1800.0:1000.0*FMath::Max(.12,GravityScale);
            if (bReturn) Velocity=FMath::Min(Velocity,-250.0);
            Height+=Velocity*Dt-.5*Down*Dt*Dt;
            Velocity-=Down*Dt;
            if (Height>=250) {Height=250; Velocity=FMath::Min(0.0,Velocity);}
            if (Height<=0) {LandingSpeed=FMath::Max(0.0,-Velocity); Clear();}
            return Height-Old;
        }
    };
    // Constant-speed rival preview, evaluated before any world sweeps.
    // Failed plans expose no partial path; successful samples use the same
    // bounded jump simulation as actual vehicle movement.
    struct FRivalJumpSample
    {
        double Distance=0.;
        double Height=0.;
    };
    struct FRivalJumpPlan
    {
        static constexpr double StepSeconds=.05;
        static constexpr int32 MaxSamples=100;
        FRivalJumpSample Samples[MaxSamples]={};
        int32 Count=0;
    };
    inline bool PlanRivalSuspensionJump(double Speed,double Gravity,double Clearance,double StraightRemaining,
        FRivalJumpPlan& Out)
    {
        Out={};
        if(!FMath::IsFinite(Speed)||Speed<=0.||!FMath::IsFinite(Gravity)||Gravity<0.||Gravity>3.||
            !FMath::IsFinite(Clearance)||Clearance<=0.||
            !FMath::IsFinite(StraightRemaining)||StraightRemaining<=Clearance)return false;
        FRivalJumpPlan Candidate;
        FArcadeJump Preview;
        if(!Preview.Start())return false;
        double Distance=0.;
        while(Preview.IsAirborne() && Candidate.Count<FRivalJumpPlan::MaxSamples)
        {
            double LandingSpeed=0.;
            Preview.Advance(FRivalJumpPlan::StepSeconds,LandingSpeed,Gravity);
            Distance+=Speed*FRivalJumpPlan::StepSeconds;
            if(!FMath::IsFinite(Distance)||Distance>StraightRemaining)return false;
            Candidate.Samples[Candidate.Count++]={Distance,Preview.GetHeight()};
        }
        if(Preview.IsAirborne()||Distance<=Clearance)return false;
        Out=Candidate;
        return true;
    }
    template<typename ClearSegment>
    inline bool ClearRivalJumpRoute(const FVector& Start,const FVector& Heading,double Deck,
        const FRivalJumpPlan& Plan,ClearSegment&& Clear)
    {
        if(Start.ContainsNaN()||Heading.ContainsNaN()||FMath::Abs(Heading.Z)>.001||
            FMath::Abs(Heading.SizeSquared2D()-1.)>.001||!FMath::IsFinite(Deck)||
            Plan.Count<=0||Plan.Count>FRivalJumpPlan::MaxSamples)return false;
        FVector Previous=Start;
        for(int32 I=0;I<Plan.Count;++I)
        {
            const auto& Sample=Plan.Samples[I];
            FVector Next=Start+Heading*Sample.Distance;
            Next.Z=Deck+Sample.Height;
            if(Next.ContainsNaN()||!Clear(Previous,Next))return false;
            Previous=Next;
        }
        return true;
    }
    // Unlike a voluntary jump, an emergency return can occur while nearly
    // stationary. Copy the live flight state so the prediction cannot alter it.
    inline bool PlanRivalRCSReturn(const FArcadeJump& Current,double Speed,double Gravity,FRivalJumpPlan& Out)
    {
        Out={};
        if(!Current.IsAirborne()||!FMath::IsFinite(Speed)||Speed<0.||
            !FMath::IsFinite(Gravity)||Gravity<0.||Gravity>3.)return false;
        FRivalJumpPlan Candidate;
        FArcadeJump Preview=Current;
        double Distance=0.;
        while(Preview.IsAirborne()&&Candidate.Count<FRivalJumpPlan::MaxSamples)
        {
            double LandingSpeed=0.;
            Preview.Advance(FRivalJumpPlan::StepSeconds,LandingSpeed,Gravity,true);
            Distance+=Speed*FRivalJumpPlan::StepSeconds;
            if(!FMath::IsFinite(Distance))return false;
            Candidate.Samples[Candidate.Count++]={Distance,Preview.GetHeight()};
        }
        if(Preview.IsAirborne()||Candidate.Count==0)return false;
        Out=Candidate;
        return true;
    }
    // Use sampled flight time for a rapid return, including a vertical
    // descent at zero planar speed. The consumer checks each chord against
    // collision and timed hazard triggers before allowing a charge spend.
    template<typename ClearSegment>
    inline bool ClearRivalRCSRoute(const FVector& Start,const FVector& PlanarVelocity,double Deck,
        const FRivalJumpPlan& Plan,ClearSegment&& Clear)
    {
        if(Start.ContainsNaN()||PlanarVelocity.ContainsNaN()||FMath::Abs(PlanarVelocity.Z)>.001||
            !FMath::IsFinite(Deck)||Plan.Count<=0||Plan.Count>FRivalJumpPlan::MaxSamples)return false;
        const double Speed=PlanarVelocity.Size2D();
        if(!FMath::IsFinite(Speed))return false;
        const FVector Direction=Speed>0.?PlanarVelocity/Speed:FVector::ZeroVector;
        // Validate the entire input before issuing any queries.
        double PreviousHeight=Start.Z-Deck;
        if(!FMath::IsFinite(PreviousHeight)||PreviousHeight<0.||PreviousHeight>250.001)return false;
        for(int32 I=0;I<Plan.Count;++I)
        {
            const auto& Sample=Plan.Samples[I];
            if(!FMath::IsFinite(Sample.Distance)||!FMath::IsFinite(Sample.Height)||
                !FMath::IsNearlyEqual(Sample.Distance,Speed*FRivalJumpPlan::StepSeconds*(I+1),.01)||
                Sample.Height<0.||Sample.Height>PreviousHeight+.001||
                (Start+Direction*Sample.Distance).ContainsNaN())return false;
            PreviousHeight=Sample.Height;
        }
        if(PreviousHeight!=0.)return false;
        FVector Previous=Start;
        for(int32 I=0;I<Plan.Count;++I)
        {
            const auto& Sample=Plan.Samples[I];
            FVector Next=Start+Direction*Sample.Distance;
            Next.Z=Deck+Sample.Height;
            if(!Clear(Previous,Next,I*FRivalJumpPlan::StepSeconds,FRivalJumpPlan::StepSeconds))return false;
            Previous=Next;
        }
        return true;
    }
    inline double LandingDamage(double Speed,double Resistance)
    {
        if (!FMath::IsFinite(Speed)||!FMath::IsFinite(Resistance)||Resistance<0||Resistance>1) return 0;
        return FMath::Clamp((Speed-400)*0.04,0.0,30.0)*Resistance;
    }
}
