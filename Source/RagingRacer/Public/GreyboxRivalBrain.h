#pragma once
#include "ArcadeDriveState.h"

namespace RagingRacer
{
    // Provisional path-following controller for the square development course.
    class FGreyboxRivalBrain
    {
        int32 NextCorner = 0;
        double Lane = 0;
        double Cruise = 0.7;
        double StuckSeconds = 0;
        double RecoverySeconds = 0;
        double RecoverySteer = 0;
    public:
        void Initialize(double LaneOffset, double Throttle)
        {
            NextCorner = 0;
            StuckSeconds = RecoverySeconds = RecoverySteer = 0;
            Lane = FMath::Clamp(LaneOffset,-200.0,200.0);
            Cruise = FMath::Clamp(Throttle,0.3,0.85);
        }
        FArcadeDriveInput Update(const FVector& Position, double Yaw, double Speed, double Dt = 0,
            double ForwardClearance = 10000, double LeftClearance = 10000, double RightClearance = 10000,
            double RearClearance = 10000)
        {
            if (Position.ContainsNaN() || !FMath::IsFinite(Yaw) || !FMath::IsFinite(Speed)) return {};
            if (!FMath::IsFinite(Dt) || Dt < 0 || Dt > 0.05 ||
                !FMath::IsFinite(ForwardClearance) || !FMath::IsFinite(LeftClearance) ||
                !FMath::IsFinite(RightClearance) || !FMath::IsFinite(RearClearance)) return {};
            if (RecoverySeconds > 0)
            {
                if (RearClearance < 200)
                {
                    RecoverySeconds = 0;
                    StuckSeconds = 0;
                    return {0,0,1};
                }
                RecoverySeconds = FMath::Max(0.0, RecoverySeconds - Dt);
                return {-0.25, RecoverySteer, 0};
            }
            if (ForwardClearance < 250 && Speed < 80) StuckSeconds += Dt;
            else StuckSeconds = 0;
            if (StuckSeconds >= 0.8)
            {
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
            const FVector Corners[] = {
                FVector(5000+Lane,-Lane,120), FVector(5000+Lane,5000+Lane,120),
                FVector(-Lane,5000+Lane,120), FVector(-Lane,-Lane,120)
            };
            FVector Delta = Corners[NextCorner]-Position;
            Delta.Z = 0;
            if (Delta.SizeSquared() < FMath::Square(350.0))
            {
                NextCorner = (NextCorner+1)%4;
                Delta = Corners[NextCorner]-Position;
                Delta.Z = 0;
            }
            const double TargetYaw = FMath::RadiansToDegrees(FMath::Atan2(Delta.Y,Delta.X));
            const double Error = FMath::FindDeltaAngleDegrees(Yaw,TargetYaw);
            const double Distance = Delta.Size();
            const double DesiredSpeed = FMath::Clamp(Distance*0.9,450.0,2200.0*Cruise);
            FArcadeDriveInput Input;
            Input.Steering = FMath::Clamp(Error/35.0,-1.0,1.0);
            Input.Throttle = FMath::Abs(Error)>50 ? 0.20 : DesiredSpeed/3000.0;
            Input.Brake = Speed > DesiredSpeed+150 ? 0.8 : 0;
            // Prefer a clearer forward diagonal; brake if neither side offers space.
            const double LookAhead = FMath::Clamp(Speed * 0.65 + 250.0, 250.0, 1500.0);
            if (ForwardClearance < LookAhead)
            {
                Input.Throttle = FMath::Min(Input.Throttle,0.2);
                if (FMath::Max(LeftClearance,RightClearance) > ForwardClearance + 150)
                    Input.Steering = FMath::Clamp(Input.Steering * 0.35 +
                        (LeftClearance > RightClearance ? -0.75 : 0.75),-1.0,1.0);
                if (ForwardClearance < Speed * 0.45 + 150)
                    Input.Brake = FMath::Max(Input.Brake,0.85);
            }
            return Input;
        }
    };
}
