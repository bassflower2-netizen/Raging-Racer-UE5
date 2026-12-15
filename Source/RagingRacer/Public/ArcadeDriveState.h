#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    // Provisional planar greybox tuning, centimetres and seconds.
    struct FArcadeDriveTuning
    {
        double MaxSpeed = 3000;
        double ReverseSpeed = 800;
        double Acceleration = 1800;
        double Brake = 3200;
        double Coast = 600;
        double Grip = 6;
        double TurnDegrees = 110;
    };
    struct FArcadeDriveInput
    {
        double Throttle = 0;
        double Steering = 0;
        double Brake = 0;
    };
    class FArcadeDriveState
    {
        FVector Velocity = FVector::ZeroVector;
        double Yaw = 0;
    public:
        FVector GetVelocity() const { return Velocity; }
        double GetYaw() const { return Yaw; }
        void Reset(double Heading = 0)
        {
            Velocity = FVector::ZeroVector;
            Yaw = FMath::IsFinite(Heading) ? FMath::UnwindDegrees(Heading) : 0;
        }
        bool Step(const FArcadeDriveInput& Input, const FArcadeDriveTuning& T, double Dt, const FVector& ExternalAcceleration = FVector::ZeroVector)
        {
            if (!FMath::IsFinite(Dt) || Dt <= 0 || Dt > 0.05 ||
                !FMath::IsFinite(Input.Throttle) || !FMath::IsFinite(Input.Steering) ||
                !FMath::IsFinite(Input.Brake) || ExternalAcceleration.ContainsNaN() || ExternalAcceleration.SizeSquared()>4000000.0) return false;
            const double Values[] = {T.MaxSpeed,T.ReverseSpeed,T.Acceleration,T.Brake,T.Coast,T.Grip,T.TurnDegrees};
            for (double V : Values) if (!FMath::IsFinite(V) || V <= 0 || V > 100000) return false;
            const FVector OldForward = FRotator(0,Yaw,0).Vector();
            const double OldSpeed = FVector::DotProduct(Velocity, OldForward);
            const double Throttle = FMath::Clamp(Input.Throttle,-1.0,1.0);
            const double Steering = FMath::Clamp(Input.Steering,-1.0,1.0);
            const double Brake = FMath::Clamp(Input.Brake,0.0,1.0);
            const double TurnFactor = FMath::Clamp(FMath::Abs(OldSpeed) / 600.0,0.0,1.0);
            Yaw = FMath::UnwindDegrees(Yaw + Steering * T.TurnDegrees * TurnFactor *
                (OldSpeed < 0 ? -1.0 : 1.0) * Dt);
            const FVector Forward = FRotator(0,Yaw,0).Vector();
            const FVector Right = FVector::CrossProduct(FVector::UpVector,Forward);
            double Long = FVector::DotProduct(Velocity,Forward);
            double Lateral = FVector::DotProduct(Velocity,Right);
            const double Target = Throttle >= 0 ? Throttle*T.MaxSpeed : Throttle*T.ReverseSpeed;
            const bool Opposite = Long * Target < 0;
            // Explicit double-precision approach: avoid float-only interpolation overloads.
            const double Goal=Brake>0 || Opposite ? 0.0 : Target;
            const double Rate=Brake>0 ? T.Brake*Brake : Opposite ? T.Brake : Throttle==0 ? T.Coast : T.Acceleration;
            const double Step=Rate*Dt;
            Long+=FMath::Clamp(Goal-Long,-Step,Step);
            Long = FMath::Clamp(Long,-T.ReverseSpeed,T.MaxSpeed);
            Lateral *= FMath::Exp(-T.Grip*Dt);
            const FVector Wind(ExternalAcceleration.X,ExternalAcceleration.Y,0);
            Velocity = (Forward*Long + Right*Lateral + Wind*Dt).GetClampedToMaxSize(T.MaxSpeed);
            return true;
        }
        // Collision consumer supplies a verified blocking normal from the world sweep.
        void ResolveWall(const FVector& Normal)
        {
            if (Normal.ContainsNaN()) return;
            const FVector N = FVector(Normal.X,Normal.Y,0).GetSafeNormal();
            const double Into = FVector::DotProduct(Velocity,N);
            if (Into < 0) Velocity -= N*Into;
        }
    };
}
