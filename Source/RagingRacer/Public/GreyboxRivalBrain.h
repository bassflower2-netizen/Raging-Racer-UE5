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
    public:
        void Initialize(double LaneOffset, double Throttle)
        {
            NextCorner = 0;
            Lane = FMath::Clamp(LaneOffset,-200.0,200.0);
            Cruise = FMath::Clamp(Throttle,0.3,0.85);
        }
        FArcadeDriveInput Update(const FVector& Position, double Yaw, double Speed)
        {
            if (Position.ContainsNaN() || !FMath::IsFinite(Yaw) || !FMath::IsFinite(Speed)) return {};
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
            return Input;
        }
    };
}
