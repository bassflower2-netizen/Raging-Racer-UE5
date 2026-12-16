#pragma once
#include "PrototypeChassisVisual.h"
namespace RagingRacer
{
    // Cosmetic state. Signed swept displacement, not requested velocity,
    // advances the markings. No input back into the drive or combat state.
    struct FDriveVisualState
    {
        double Travel=0,Time=0,SpeedFraction=0;
        void Reset(){Travel=Time=SpeedFraction=0;}
        bool Advance(double SignedDistance,double Seconds)
        {
            if(!FMath::IsFinite(SignedDistance)||!FMath::IsFinite(Seconds)||
                Seconds<=0||Seconds>.05||FMath::Abs(SignedDistance)>1000)return false;
            Travel+=SignedDistance;
            Time+=Seconds;
            SpeedFraction=FMath::Clamp(FMath::Abs(SignedDistance)/Seconds/3000.,0.,1.);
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
        if(!FMath::IsFinite(S.Travel)||!FMath::IsFinite(S.Time)||!FMath::IsFinite(S.SpeedFraction))return false;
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
        else return false;
        if(R.Location.ContainsNaN()||R.Size.ContainsNaN())return false;
        Out=R;return true;
    }
}
