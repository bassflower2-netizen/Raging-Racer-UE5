#pragma once
#include "PrototypeChassisVisual.h"
namespace RagingRacer
{
    // Cosmetic state. Signed swept displacement, not requested velocity,
    // advances the markings. No input back into the drive or combat state.
    struct FDriveVisualState
    {
        double Travel=0,Time=0,SpeedFraction=0,Steering=0,Braking=0;
        void Reset(){Travel=Time=SpeedFraction=Steering=Braking=0;}
        bool Advance(double SignedDistance,double Seconds,double SteeringInput=0,double BrakeInput=0)
        {
            if(!FMath::IsFinite(SignedDistance)||!FMath::IsFinite(Seconds)||
                Seconds<=0||Seconds>.05||FMath::Abs(SignedDistance)>1000||
                !FMath::IsFinite(SteeringInput)||!FMath::IsFinite(BrakeInput))return false;
            Travel+=SignedDistance;
            Time+=Seconds;
            SpeedFraction=FMath::Clamp(FMath::Abs(SignedDistance)/Seconds/3000.,0.,1.);
            const double Target=FMath::Clamp(SteeringInput,-1.,1.);
            Steering+=FMath::Clamp(Target-Steering,-8.*Seconds,8.*Seconds);
            Braking=FMath::Clamp(BrakeInput,0.,1.);
            return true;
        }
    };
    struct FDriveVisualPose
    {
        FVector Location,Size;
        double Pitch,Yaw,Roll;
    };
    inline bool SampleDriveVisualPose(const FChassisPart& P,const FDriveVisualState& S,FDriveVisualPose& Out)
    {
        FDriveVisualPose R{P.Location,P.Size,P.Pitch,P.Yaw,P.Roll};
        if(!FMath::IsFinite(S.Travel)||!FMath::IsFinite(S.Time)||!FMath::IsFinite(S.SpeedFraction)||
            !FMath::IsFinite(S.Steering)||!FMath::IsFinite(S.Braking))return false;
        if(P.Role==EChassisRole::WheelStripe)
        {
            if(P.TravelRadius<=0)return false;
            const double Angle=FMath::Fmod(-S.Travel/P.TravelRadius,6.283185307179586);
            const double Sin=FMath::Sin(Angle),Cos=FMath::Sin(Angle+1.5707963267948966);
            const FVector Offset=P.Location-P.Pivot;
            R.Location=P.Pivot+FVector(Offset.X*Cos-Offset.Z*Sin,Offset.Y,Offset.X*Sin+Offset.Z*Cos);
            R.Pitch=P.Pitch+FMath::RadiansToDegrees(Angle);
        }
        else if(P.Role==EChassisRole::TrackStripe)
        {
            if(P.TravelRadius<=0)return false;
            const double Range=2*P.TravelRadius;
            double X=FMath::Fmod(-S.Travel+P.TravelRadius,Range);
            if(X<0)X+=Range;
            R.Location=P.Pivot+FVector(X-P.TravelRadius,0,0);
        }
        else if(P.Role==EChassisRole::Thruster)
        {
            // Readable pulse of the nozzle geometry; not a new active ability.
            const double Pulse=1+FMath::Clamp(S.SpeedFraction,0.,1.)*(.12+.08*FMath::Sin(S.Time*18));
            R.Size.Z*=Pulse;
        }
        else if(P.Role==EChassisRole::Taillamp)
        {
            // Cosmetic brake indication without dynamic lights or material allocations.
            R.Size.Y*=1.+.45*FMath::Clamp(S.Braking,0.,1.);
            R.Size.Z*=1.+.30*FMath::Clamp(S.Braking,0.,1.);
        }
        else if(!P.Steerable||(P.Role!=EChassisRole::Wheel&&P.Role!=EChassisRole::WheelHub))return false;
        if(P.Steerable)
        {
            const double Degrees=28.*FMath::Clamp(S.Steering,-1.,1.);
            const double Angle=Degrees*0.017453292519943295;
            const double Sin=FMath::Sin(Angle),Cos=FMath::Sin(Angle+1.5707963267948966);
            const FVector Offset=R.Location-P.Pivot;
            R.Location=P.Pivot+FVector(Offset.X*Cos-Offset.Y*Sin,Offset.X*Sin+Offset.Y*Cos,Offset.Z);
            R.Yaw+=Degrees;
        }
        if(R.Location.ContainsNaN()||R.Size.ContainsNaN())return false;
        Out=R;return true;
    }
}
