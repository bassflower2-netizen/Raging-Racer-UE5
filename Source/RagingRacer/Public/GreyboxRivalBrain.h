#pragma once
#include "ArcadeDriveState.h"
#include "RivalStraightPace.h"
#include "GreyboxCourse.h"
#include "WorldDriveTuning.h"
#include "DriverTactics.h"
#include "RivalPickupPolicy.h"
#include "RivalPassingPolicy.h"
#include "RivalRaceStrategy.h"
#include "RivalDefensePolicy.h"
#include "RivalRouteRecovery.h"

namespace RagingRacer
{
    // Provisional path-following controller for the square development course.
    class FGreyboxRivalBrain
    {
        int32 NextCorner = 0;
        FGreyboxCourse Course;
        double Lane = 0;
        double Cruise = 0.7;
        FDriverTactics Tactics;
        double StuckSeconds = 0;
        bool bBlockedMotion = false;
        double RecoverySeconds = 0;
        double RecoverySteer = 0;
        FRivalPassingState Passing;
        FRivalDefenseState Defense;
        FRivalHazardDetourState HazardDetour;
        double PickupScanRemaining=0;
        bool bCheckpointRoute=false;
        bool bRouteRecovering=false;
        FVector RouteTarget=FVector::ZeroVector;
    public:
        void Initialize(double LaneOffset, double Throttle, const FGreyboxCourse& InCourse = {}, const FDriverTactics& InTactics = {})
        {
            Course = InCourse;
            Passing.Clear();
            Defense.Clear(); HazardDetour.Clear();
            PickupScanRemaining=0;
            Tactics=InTactics;
            NextCorner = 0;
            bCheckpointRoute=bRouteRecovering=false;
            StuckSeconds = RecoverySeconds = RecoverySteer = 0;
            bBlockedMotion=false;
            Lane = FMath::Clamp(LaneOffset,-200.0,200.0);
            Cruise = FMath::Clamp(Throttle,0.3,0.85);
        }
        void ResetTransientManeuvers()
        {
            Passing.Clear(); Defense.Clear(); HazardDetour.Clear();
            StuckSeconds=RecoverySeconds=RecoverySteer=0;
            bBlockedMotion=false;
            PickupScanRemaining=0;
            bRouteRecovering=false;
        }
        bool ShouldScanPickups(double Dt)
        {
            if(!FMath::IsFinite(Dt)||Dt<=0||Dt>.05) return false;
            PickupScanRemaining-=Dt;
            if(PickupScanRemaining>0) return false;
            PickupScanRemaining=.10;
            return true;
        }
        // A near-zero swept movement can be blocked at the side even when
        // the forward probe reports clear road. Use actual motion feedback.
        void NotifyMotionResult(double MotionFraction,double Distance,double Seconds)
        {
            bBlockedMotion=FMath::IsFinite(MotionFraction)&&FMath::IsFinite(Distance)&&
                FMath::IsFinite(Seconds)&&Seconds>0&&Seconds<=.05&&MotionFraction>=0&&
                MotionFraction<.25&&Distance>=0&&Distance<80.0*Seconds;
        }
        // Failed route resolution must not suppress a collision recovery.
        // Mark only blocked or almost stationary missing-route cases.
        void NotifyMissingRoute(double Speed)
        {
            if(FMath::IsFinite(Speed)&&Speed<80)bBlockedMotion=true;
        }
        bool NeedsRearProbe(double Speed,double ForwardClearance) const
        {
            return RecoverySeconds>0 || bBlockedMotion || (Speed<80 && ForwardClearance<250);
        }
        const FGreyboxCourse& GetCourse() const {return Course;}
        double GetBrakeMargin() const {return Tactics.BrakeMargin;}
        FRivalDefenseState& GetDefenseState(){return Defense;}
        FRivalPassingState& GetPassingState(){return Passing;}
        FRivalHazardDetourState& GetHazardDetourState(){return HazardDetour;}
        void SynchronizeRoute(int32 NextGate,const FVector& Position,double Speed=0)
        {
            const auto Route=ResolveRivalRoute(Course,NextGate,Position,Lane,Speed,bRouteRecovering);
            bCheckpointRoute=true;
            bRouteRecovering=Route.bRecovering;
            RouteTarget=Route.Point;
            if(bRouteRecovering){Passing.Stop();Defense.Stop();HazardDetour.Clear();}
        }
        void SetDefinedRouteTarget(const FVector& Target,bool Recovering=false)
        {
            bCheckpointRoute=true;bRouteRecovering=Recovering;RouteTarget=Target;
            if(Recovering){Passing.Stop();Defense.Stop();HazardDetour.Clear();}
        }
        bool IsRouteRecovering() const{return bRouteRecovering;}
        bool IsMotionRecovering()const{return RecoverySeconds>0||bBlockedMotion;}
        FVector GetRouteCorner() const { return bCheckpointRoute?RouteTarget:Course.Corner(NextCorner,Lane); }
        FArcadeDriveInput Update(const FVector& Position, double Yaw, double Speed, double Dt = 0,
            double ForwardClearance = 10000, double LeftClearance = 10000, double RightClearance = 10000,
            double RearClearance = 10000, const FArcadeDriveTuning& Tuning = {}, double LateralSpeed = 0, const FVector* PickupTarget = nullptr,const FVector* PassTarget = nullptr,const FRivalRaceStrategy& Strategy = {},const FVector* DefenseTarget = nullptr,bool bValidatedDefinedTactics=false,double BendSpeedLimit=0,
            ERivalStraightBoost StraightBoost=ERivalStraightBoost::None,const FVector* HazardTarget=nullptr,double SportHorizon=0.)
        {
            if (Position.ContainsNaN() || !FMath::IsFinite(Yaw) || !FMath::IsFinite(Speed)) return {};
            if (!FMath::IsFinite(Dt) || Dt < 0 || Dt > 0.05 ||
                !FMath::IsFinite(ForwardClearance) || !FMath::IsFinite(LeftClearance) ||
                !FMath::IsFinite(RightClearance) || !FMath::IsFinite(RearClearance) || !FMath::IsFinite(LateralSpeed) ||
                !FMath::IsFinite(Tuning.Grip) || Tuning.Grip <= 0 ||
                !FMath::IsFinite(Tuning.Brake) || Tuning.Brake <= 0 ||
                !FMath::IsFinite(Tuning.MaxSpeed) || Tuning.MaxSpeed <= 0) return {};
            if (RecoverySeconds > 0)
            {
                Passing.Stop(); Defense.Stop(); HazardDetour.Clear();
                if (RearClearance < 200)
                {
                    RecoverySeconds = 0;
                    StuckSeconds = 0;
                    return {0,0,1};
                }
                RecoverySeconds = FMath::Max(0.0, RecoverySeconds - Dt);
                return {-0.25, RecoverySteer, 0};
            }
            if (bBlockedMotion || (ForwardClearance < 250 && Speed < 80)) StuckSeconds += Dt;
            else StuckSeconds = 0;
            if (StuckSeconds >= 0.8)
            {
                Passing.Stop(); Defense.Stop(); HazardDetour.Clear();
                if (RearClearance < 300)
                {
                    StuckSeconds = 0;
                    return {0,0,1};
                }
                RecoverySeconds = 0.65;
                RecoverySteer = LeftClearance > RightClearance ? 1.0 : -1.0;
                StuckSeconds = 0;
                return {-0.25, RecoverySteer, 0};
            }
            if(bCheckpointRoute && FVector::DistSquared2D(GetRouteCorner(),Position)<1)
            {
                Passing.Stop();Defense.Stop();HazardDetour.Clear();
                return {0,0,1};
            }
            FVector Delta = GetRouteCorner()-Position;
            Delta.Z = 0;
            if (!bCheckpointRoute && Delta.SizeSquared() < FMath::Square(350.0))
            {
                NextCorner = (NextCorner+1)%4;
                Delta = Course.Corner(NextCorner,Lane)-Position;
                Delta.Z = 0;
            }
            const bool bAvoidingHazard=!bRouteRecovering&&bValidatedDefinedTactics&&HazardTarget&&
                !HazardTarget->ContainsNaN()&&FVector::DistSquared2D(Position,*HazardTarget)>1.;
            const bool bPassing=!bAvoidingHazard&&!bRouteRecovering && PassTarget && !PassTarget->ContainsNaN() && (bValidatedDefinedTactics||Delta.Size2D()>1800);
            const bool bPickup=!bAvoidingHazard&&!bRouteRecovering && PickupTarget && !PickupTarget->ContainsNaN() && (bValidatedDefinedTactics||PickupRouteScore(Course,Position,GetRouteCorner(),*PickupTarget,1)>0);
            const bool bDefending=!bAvoidingHazard&&!bRouteRecovering && DefenseTarget && !DefenseTarget->ContainsNaN() && (bValidatedDefinedTactics||Delta.Size2D()>2200);
            const FVector Aim=bAvoidingHazard ? *HazardTarget-Position : bPassing ? *PassTarget-Position : bPickup ? *PickupTarget-Position : bDefending ? *DefenseTarget-Position : Delta;
            const double TargetYaw = FMath::RadiansToDegrees(FMath::Atan2(Aim.Y,Aim.X));
            const double Error = FMath::FindDeltaAngleDegrees(Yaw,TargetYaw);
            const double Distance = Delta.Size();
            const double GripFactor = FMath::Clamp(Tuning.Grip/6.0,0.2,1.5);
            const double CornerSpeed = 450.0*FMath::Sqrt(GripFactor);
            const double CruiseSpeed = FMath::Min(2200.0*Cruise*Tactics.Pace*Strategy.Pace,Tuning.MaxSpeed*0.85);
            const double BrakeDistance = FMath::Max(0.0,Distance-350.0);
            const double ApproachSpeed = FMath::Sqrt(FMath::Square(CornerSpeed)+2.0*Tuning.Brake*0.65*BrakeDistance/(Tactics.BrakeMargin*Strategy.BrakeMargin));
            const double HeadingSpeed = FMath::Lerp(CruiseSpeed,CornerSpeed,
                FMath::Clamp(FMath::Abs(Error)/65.0,0.0,1.0));
            double DesiredSpeed = FMath::Min(bRouteRecovering?FMath::Min(HeadingSpeed,650.0):HeadingSpeed,ApproachSpeed);
            // The short steering target limits approach speed even on a straight.
            // Carry active thrust into the pace request only with a separate
            // clear route horizon. The normal bend and braking limits still apply.
            if(StraightBoost!=ERivalStraightBoost::None&&!bAvoidingHazard&&!bRouteRecovering&&!bBlockedMotion&&!bPassing&&!bPickup&&!bDefending&&
                ForwardClearance>1800.&&FMath::Abs(Error)<5.)
                DesiredSpeed=FMath::Min(CruiseSpeed,DesiredSpeed*RivalStraightMultiplier(StraightBoost));
            if(bValidatedDefinedTactics&&SportHorizon>0.&&SportHorizon<=ForwardClearance&&
                !bAvoidingHazard&&!bRouteRecovering&&!bBlockedMotion&&!bPassing&&!bPickup&&!bDefending)
                DesiredSpeed=RivalSportPace(DesiredSpeed,HeadingSpeed,SportHorizon,Error);
            if(!bRouteRecovering&&FMath::IsFinite(BendSpeedLimit)&&BendSpeedLimit>0)
                DesiredSpeed=FMath::Min(DesiredSpeed,BendSpeedLimit);
            if(bAvoidingHazard)DesiredSpeed=FMath::Min(DesiredSpeed,CruiseSpeed*.80);
            if(bPickup&&!bPassing)
            {
                const double PickupLimit=PickupApproachSpeedLimit(Delta,Aim,Tuning.Grip);
                if(PickupLimit>0)DesiredSpeed=FMath::Min(DesiredSpeed,PickupLimit);
            }
            FArcadeDriveInput Input;
            // Steer toward the route while damping sideways velocity on low grip.
            const double DriftCorrection = FMath::Clamp(LateralSpeed/900.0,-0.35,0.35) * FMath::Clamp(1.0-GripFactor,0.0,1.0);
            Input.Steering = FMath::Clamp(Error/35.0-DriftCorrection,-1.0,1.0);
            Input.Throttle = FMath::Abs(Error)>50 ? 0.20 : DesiredSpeed/Tuning.MaxSpeed;
            Input.Brake = Speed > DesiredSpeed+150 ? 0.8 : 0;
            // Prefer a clearer forward diagonal; brake if neither side offers space.
            const double StoppingDistance = FMath::Square(FMath::Max(0.0,Speed))/(2.0*Tuning.Brake*0.65)*Tactics.BrakeMargin*Strategy.BrakeMargin;
            const double LookAhead = FMath::Clamp(FMath::Max(Speed*0.65,StoppingDistance)+250.0,250.0,3000.0);
            // A verified passing lane can preserve pace, but never bypass
            // speed-dependent emergency braking while still facing traffic.
            const double EmergencyDistance=FMath::Max(Speed*0.45,StoppingDistance)+150.;
            if (ForwardClearance < LookAhead && (!bPassing || ForwardClearance<FMath::Max(350.,EmergencyDistance)))
            {
                Input.Throttle = FMath::Min(Input.Throttle,0.2);
                if (FMath::Max(LeftClearance,RightClearance) > ForwardClearance + 150)
                    Input.Steering = FMath::Clamp(Input.Steering * 0.35 +
                        (LeftClearance > RightClearance ? -0.75 : 0.75),-1.0,1.0);
                if (ForwardClearance < EmergencyDistance)
                {
                    Input.Brake = FMath::Max(Input.Brake,0.85);
                    // Invalidate the committed pass so the next planning tick
                    // must re-evaluate traffic instead of immediately retrying.
                    if(bPassing)Passing.Stop();
                    // Defensive positioning is also subordinate to emergency avoidance.
                    if(bDefending)Defense.Stop();
                    if(bAvoidingHazard)HazardDetour.Clear();
                }
            }
            return Input;
        }
    };
}
