#pragma once
#include "CombatDispatch.h"
#include "MireCombatRules.h"
#include "MagmaCombatRules.h"
#include "GaleCombatRules.h"
#include "AcidCombatRules.h"
#include "TitanCombatRules.h"
#include "CanyonCombatRules.h"
#include "ZeroGCombatRules.h"
#include "HydroCombatRules.h"
#include "SporeCombatRules.h"
#include "NeonCombatRules.h"

namespace RagingRacer
{
    // Shared planar geometry for the fictional greybox combat consumers.
    inline constexpr double MicroProjectileSpeed=4000.0;
    inline constexpr double MicroProjectileDamage=35.0;
    inline constexpr double MicroProjectileRadius=18.0;
    inline constexpr double DefaultProjectileLifetime=2.0;
    struct FProjectileBallistics
    {
        double Speed=MicroProjectileSpeed;
        double Damage=MicroProjectileDamage;
        double Radius=MicroProjectileRadius;
        double Lifetime=DefaultProjectileLifetime;
    };
    inline bool ResolveProjectileBallistics(EProjectileProfile Profile,FProjectileBallistics& Out)
    {
        switch(Profile)
        {
            case EProjectileProfile::Micro: Out={};return true;
            case EProjectileProfile::Mire: Out={FMirePlasmaProfile::Speed,FMirePlasmaProfile::Damage,FMirePlasmaProfile::Radius,FMirePlasmaProfile::Lifetime};return true;
            case EProjectileProfile::Salvo: Out={MicroProjectileSpeed,MagmaRocketDamage,MicroProjectileRadius,DefaultProjectileLifetime};return true;
            case EProjectileProfile::Rotary: Out={GalePlasmaSpeed,GalePlasmaDamage,GalePlasmaRadius,DefaultProjectileLifetime};return true;
            case EProjectileProfile::RearNail: Out={GaleNailSpeed,GaleNailDamage,10.,DefaultProjectileLifetime};return true;
            case EProjectileProfile::Acid: Out={3200.,AcidImpactDamage,MicroProjectileRadius,DefaultProjectileLifetime};return true;
            case EProjectileProfile::Heavy: Out={TitanRocketSpeed,TitanRocketDamage,30.,DefaultProjectileLifetime};return true;
            case EProjectileProfile::Rapid: Out={RapidRocketSpeed,RapidRocketDamage,MicroProjectileRadius,DefaultProjectileLifetime};return true;
            case EProjectileProfile::Vacuum: Out={VacuumPlasmaSpeed,VacuumPlasmaDamage,MicroProjectileRadius,DefaultProjectileLifetime};return true;
        }
        return false;
    }
    // Never sweep beyond a projectile's remaining active flight time.
    inline double ActiveProjectileStep(double Age,double Seconds,double Lifetime)
    {
        if(!FMath::IsFinite(Age)||!FMath::IsFinite(Seconds)||!FMath::IsFinite(Lifetime)||
            Age<0.||Seconds<=0.||Lifetime<=Age)return 0.;
        return FMath::Min(Seconds,Lifetime-Age);
    }
    // Constant-velocity forecast for a short defensive reaction window.
    // The real collision sweep remains authoritative, especially for steering,
    // gravity and guided projectiles.
    inline constexpr double IncomingProjectileHorizon=.30;
    inline bool PredictLinearContact(const FVector& ShotPosition,const FVector& ShotVelocity,
        const FVector& TargetPosition,const FVector& TargetVelocity,double CombinedRadius,
        double Window,double& ContactSeconds)
    {
        if(ShotPosition.ContainsNaN()||ShotVelocity.ContainsNaN()||
            TargetPosition.ContainsNaN()||TargetVelocity.ContainsNaN()||
            !FMath::IsFinite(CombinedRadius)||CombinedRadius<=0.||
            !FMath::IsFinite(Window)||Window<=0.)return false;
        const FVector R=ShotPosition-TargetPosition,V=ShotVelocity-TargetVelocity;
        const double C=R.SizeSquared()-FMath::Square(CombinedRadius);
        const double A=V.SizeSquared(),B=FVector::DotProduct(R,V);
        if(!FMath::IsFinite(C)||!FMath::IsFinite(A)||!FMath::IsFinite(B))return false;
        if(C<=0.){ContactSeconds=0.;return true;}
        if(A<=0.||B>=0.)return false;
        const double Discriminant=B*B-A*C;
        if(!FMath::IsFinite(Discriminant)||Discriminant<0.)return false;
        const double T=C/(-B+FMath::Sqrt(Discriminant));
        if(!FMath::IsFinite(T)||T<0.||T>Window)return false;
        ContactSeconds=T;
        return true;
    }
    inline bool PredictProjectileContact(const FVector& ShotPosition,const FVector& ShotVelocity,
        const FVector& TargetPosition,const FVector& TargetVelocity,double CombinedRadius,
        double RemainingLifetime,double& ContactSeconds)
    {
        return FMath::IsFinite(RemainingLifetime)&&PredictLinearContact(ShotPosition,ShotVelocity,
            TargetPosition,TargetVelocity,CombinedRadius,FMath::Min(RemainingLifetime,IncomingProjectileHorizon),ContactSeconds);
    }
    struct FForwardBeamProfile
    {
        double Range=0.;
        double Damage=0.;
        double Offsets[3]={};
        int32 Count=0;
    };
    inline bool ResolveForwardBeam(const FString& Vehicle,FForwardBeamProfile& Out)
    {
        if(Vehicle==TEXT("V02"))Out={1800.,30.,{0.,0.,0.},1};
        else if(Vehicle==TEXT("V05"))Out={HydroPulseRange,HydroPulseDamage,{-HydroPulseOffset,HydroPulseOffset,0.},2};
        else if(Vehicle==TEXT("V09"))Out={CuttingLaserRange,CuttingLaserDamage,{0.,0.,0.},1};
        else if(Vehicle==TEXT("V12"))Out={PulseBatteryRange,PulseBatteryDamage,{-75.,0.,75.},3};
        else return false;
        return true;
    }
    // The effect, attack preview, and threat preview must use identical rays.
    inline bool BuildForwardBeamRay(const FForwardBeamProfile& Profile,int32 Index,
        const FVector& Origin,const FVector& Forward,const FVector& Right,FVector& Start,FVector& End)
    {
        if(Profile.Count<1||Profile.Count>3||Index<0||Index>=Profile.Count||
            !FMath::IsFinite(Profile.Range)||Profile.Range<=0.||!FMath::IsFinite(Profile.Offsets[Index])||
            Origin.ContainsNaN()||Forward.ContainsNaN()||Right.ContainsNaN())return false;
        const FVector A=Origin+Right*Profile.Offsets[Index];
        const FVector B=A+Forward*Profile.Range;
        if(A.ContainsNaN()||B.ContainsNaN())return false;
        Start=A;End=B;
        return true;
    }
    inline constexpr double HazardLifetime=12.0;
    inline constexpr double HazardArmSeconds=.25;
    inline constexpr double CaltropRadius=170.0;
    inline constexpr double CaltropDamage=25.0;
    inline constexpr double RearHazardOffset=240.0;
    inline double GuidedProjectileYaw(double Yaw,const FVector& Delta,double Seconds)
    {
        const double Desired=FMath::RadiansToDegrees(FMath::Atan2(Delta.Y,Delta.X));
        const double Error=FMath::FindDeltaAngleDegrees(Yaw,Desired);
        return Yaw+FMath::Clamp(Error,-180.0*Seconds,180.0*Seconds);
    }
    // The short guided forecast follows the same yaw-rate rule as Step.
    inline constexpr int32 GuidedForecastSteps=15;
    struct FProjectileForecastInput
    {
        FVector Position=FVector::ZeroVector,Forward=FVector::ZeroVector;
        double Yaw=0.,Speed=0.;
        FVector TargetPosition=FVector::ZeroVector,TargetVelocity=FVector::ZeroVector;
        double CombinedRadius=0.,RemainingLifetime=0.;
        bool Guided=false;
        FVector GuidePosition=FVector::ZeroVector,GuideVelocity=FVector::ZeroVector;
    };
    struct FProjectileThreatPath
    {
        FVector Points[GuidedForecastSteps+1];
        FVector ImpactForward=FVector::ZeroVector;
        double ContactSeconds=0.;
        int32 Count=0;
    };
    // Conservative rejection only: even a fully turning projectile cannot
    // cover more than speed times the short remaining forecast window.
    inline bool MayProjectileReachTarget(const FProjectileForecastInput& Input)
    {
        if(Input.Position.ContainsNaN()||Input.Forward.ContainsNaN()||Input.TargetPosition.ContainsNaN()||Input.TargetVelocity.ContainsNaN()||
            !FMath::IsFinite(Input.Speed)||Input.Speed<=0.||!FMath::IsFinite(Input.CombinedRadius)||Input.CombinedRadius<=0.||
            !FMath::IsFinite(Input.RemainingLifetime)||Input.RemainingLifetime<=0.)return false;
        const double Window=FMath::Min(Input.RemainingLifetime,IncomingProjectileHorizon);
        const double Reach=Input.CombinedRadius+(Input.Speed*FMath::Max(1.,Input.Forward.Size())+Input.TargetVelocity.Size())*Window;
        const double DistanceSquared=(Input.TargetPosition-Input.Position).SizeSquared();
        return FMath::IsFinite(Reach)&&FMath::IsFinite(DistanceSquared)&&DistanceSquared<=FMath::Square(Reach+1.e-6);
    }
    inline bool PredictProjectileThreatPath(const FProjectileForecastInput& Input,FProjectileThreatPath& Out)
    {
        Out.Count=0;Out.ContactSeconds=0.;Out.ImpactForward=FVector::ZeroVector;
        if(!MayProjectileReachTarget(Input)||!FMath::IsFinite(Input.Yaw)||Input.Forward.ContainsNaN()||
            (Input.Guided&&(Input.GuidePosition.ContainsNaN()||Input.GuideVelocity.ContainsNaN())))return false;
        const double Window=FMath::Min(Input.RemainingLifetime,IncomingProjectileHorizon);
        const double Slice=Input.Guided?IncomingProjectileHorizon/GuidedForecastSteps:Window;
        FVector Position=Input.Position,Forward=Input.Forward;
        double Elapsed=0.,Yaw=Input.Yaw;
        FProjectileThreatPath Path{};
        Path.Points[0]=Position;
        for(int32 I=0;I<GuidedForecastSteps&&Elapsed<Window;++I)
        {
            const double Dt=FMath::Min(Slice,Window-Elapsed);
            if(Input.Guided)
            {
                Yaw=GuidedProjectileYaw(Yaw,Input.GuidePosition+Input.GuideVelocity*Elapsed-Position,Dt);
                Forward=FRotator(0,Yaw,0).Vector();
            }
            const FVector Velocity=Forward*Input.Speed;
            double HitTime=0.;
            if(PredictProjectileContact(Position,Velocity,Input.TargetPosition+Input.TargetVelocity*Elapsed,
                Input.TargetVelocity,Input.CombinedRadius,Dt,HitTime))
            {
                if(HitTime>0.)Path.Points[++Path.Count]=Position+Velocity*HitTime;
                Path.ImpactForward=Forward;
                Path.ContactSeconds=Elapsed+HitTime;
                Out.Count=Path.Count;Out.ImpactForward=Path.ImpactForward;Out.ContactSeconds=Path.ContactSeconds;
                for(int32 J=0;J<=Path.Count;++J)Out.Points[J]=Path.Points[J];
                return true;
            }
            Position=Position+Velocity*Dt;
            Path.Points[++Path.Count]=Position;
            Elapsed+=Dt;
            if(!Input.Guided)break;
        }
        return false;
    }
    inline EHitDirection ClassifyImpact(double Alignment)
    {
        return Alignment>.5?EHitDirection::Front:Alignment<-.5?EHitDirection::Rear:EHitDirection::Side;
    }
    inline bool HazardInRange(const FVector& Delta,double Radius)
    {
        return !Delta.ContainsNaN() && FMath::IsFinite(Radius) && Radius>0 &&
            FMath::Abs(Delta.Z)<=160 && Delta.SizeSquared2D()<=FMath::Square(Radius);
    }
    // Predict the first short contact with an armed, still-live ground hazard.
    // Clip the interval by arming delay and the same vertical band as Step.
    inline bool PredictHazardContactWithin(const FVector& Hazard,const FVector& Target,const FVector& Velocity,
        double Radius,double Age,double Horizon,double& ContactSeconds)
    {
        if(!FMath::IsFinite(Horizon)||Horizon<=0.)return false;
        if(Hazard.ContainsNaN()||Target.ContainsNaN()||Velocity.ContainsNaN()||
            !FMath::IsFinite(Radius)||Radius<=0.||!FMath::IsFinite(Age)||Age<0.||Age>=HazardLifetime)return false;
        double Begin=FMath::Max(0.,HazardArmSeconds-Age);
        const double Expiry=HazardLifetime-Age;
        double End=FMath::Min(Horizon,Expiry);
        const double Z=Target.Z-Hazard.Z;
        if(FMath::Abs(Velocity.Z)<=UE_SMALL_NUMBER)
        {
            if(FMath::Abs(Z)>160.)return false;
        }
        else
        {
            const double T1=(-160.-Z)/Velocity.Z,T2=(160.-Z)/Velocity.Z;
            Begin=FMath::Max(Begin,FMath::Min(T1,T2));
            End=FMath::Min(End,FMath::Max(T1,T2));
        }
        if(Begin>End||Begin>=Expiry)return false;
        const FVector Start=Target+Velocity*Begin;
        const FVector PlanarHazard(Hazard.X,Hazard.Y,0.),PlanarStart(Start.X,Start.Y,0.);
        const FVector PlanarVelocity(Velocity.X,Velocity.Y,0.);
        double Time=0.;
        if((PlanarStart-PlanarHazard).SizeSquared()>FMath::Square(Radius)&&
            !PredictLinearContact(PlanarHazard,FVector::ZeroVector,PlanarStart,PlanarVelocity,Radius,End-Begin,Time))return false;
        const double Contact=Begin+Time;
        if(Contact>=Expiry||Contact>End)return false;
        ContactSeconds=Contact;
        return true;
    }
    inline bool PredictHazardContact(const FVector& Hazard,const FVector& Target,const FVector& Velocity,
        double Radius,double Age,double& ContactSeconds)
    {
        return PredictHazardContactWithin(Hazard,Target,Velocity,Radius,Age,IncomingProjectileHorizon,ContactSeconds);
    }
    // Check an optional steering chord over its estimated traversal time.
    // The test is conservative at expiry and uses the actual trigger radius,
    // with an extra planning margin supplied by the caller.
    inline bool HazardBlocksRouteChord(const FVector& Hazard,const FVector& A,const FVector& B,
        double Radius,double Age,double TravelSeconds)
    {
        if(Hazard.ContainsNaN()||A.ContainsNaN()||B.ContainsNaN()||
            !FMath::IsFinite(Radius)||Radius<=0.||!FMath::IsFinite(Age)||Age<0.||Age>=HazardLifetime||
            !FMath::IsFinite(TravelSeconds)||TravelSeconds<=0.)return false;
        double Begin=FMath::Max(0.,(HazardArmSeconds-Age)/TravelSeconds);
        double End=FMath::Min(1.,(HazardLifetime-Age)/TravelSeconds);
        const FVector Delta=B-A,Offset=A-Hazard;
        if(FMath::Abs(Delta.Z)<=UE_SMALL_NUMBER)
        {
            if(FMath::Abs(Offset.Z)>160.)return false;
        }
        else
        {
            const double T1=(-160.-Offset.Z)/Delta.Z,T2=(160.-Offset.Z)/Delta.Z;
            Begin=FMath::Max(Begin,FMath::Min(T1,T2));
            End=FMath::Min(End,FMath::Max(T1,T2));
        }
        if(Begin>End)return false;
        const double PlanarLengthSquared=Delta.SizeSquared2D();
        const double Closest=PlanarLengthSquared>0.?
            FMath::Clamp(-(Offset.X*Delta.X+Offset.Y*Delta.Y)/PlanarLengthSquared,Begin,End):Begin;
        return (Offset+Delta*Closest).SizeSquared2D()<=FMath::Square(Radius);
    }
    inline double HazardRouteTravelSeconds(const FVector& A,const FVector& B,double Speed)
    {
        if(A.ContainsNaN()||B.ContainsNaN()||!FMath::IsFinite(Speed)||Speed<0.)return 0.;
        return FVector::Dist2D(A,B)/FMath::Max(600.,Speed);
    }
    inline constexpr double HazardRouteSafetyMargin=50.;
    // The second leg starts when the racer reaches the first waypoint.
    // Rebuild from the current position each tick, including after the switch
    // to the exit. A direct leg then has zero delay again.
    struct FHazardRouteLeg
    {
        FVector A,B;
        double Delay,Travel;
        FHazardRouteLeg(const FVector& Position,const FVector& From,const FVector& To,double Speed)
            : A(From),B(To),Delay(HazardRouteTravelSeconds(Position,From,Speed)),
              Travel(HazardRouteTravelSeconds(From,To,Speed)) {}
        // Sampled flight can have zero planar movement but still consumes
        // real simulation time. Do not infer its timing from XY distance.
        FHazardRouteLeg(const FVector& From,const FVector& To,double StartSeconds,double Duration)
            : A(From),B(To),Delay(StartSeconds),Travel(Duration) {}
        bool BlockedBy(const FVector& Hazard,double Radius,double Age) const
        {
            // Reject distant traps relative to this leg, not the current
            // vehicle. A landing or second waypoint can be far from the start.
            const double R=Radius+HazardRouteSafetyMargin;
            if(Hazard.X<FMath::Min(A.X,B.X)-R||Hazard.X>FMath::Max(A.X,B.X)+R||
                Hazard.Y<FMath::Min(A.Y,B.Y)-R||Hazard.Y>FMath::Max(A.Y,B.Y)+R)return false;
            return FMath::IsFinite(Delay)&&Delay>=0.&&Age>=0.&&Radius>0.&&HazardBlocksRouteChord(Hazard,A,B,R,Age+Delay,Travel);
        }
    };

}
