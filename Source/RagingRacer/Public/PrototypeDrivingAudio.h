#pragma once
#include "RaceAudioSynthesis.h"
#include "ArcadeDriveState.h"
namespace RagingRacer
{
    struct FDriveAudioLoad { double Throttle=0,Brake=0; };
    inline void AdvanceDriveAudioLoad(FDriveAudioLoad& L,const FArcadeDriveInput& Input,double Seconds)
    {
        if(!FMath::IsFinite(Seconds)||Seconds<=0||Seconds>.05||
           !FMath::IsFinite(Input.Throttle)||!FMath::IsFinite(Input.Brake))return;
        const double Step=Seconds*5.;
        L.Throttle+=FMath::Clamp(FMath::Abs(FMath::Clamp(Input.Throttle,-1.,1.))-L.Throttle,-Step,Step);
        L.Brake+=FMath::Clamp(FMath::Clamp(Input.Brake,0.,1.)-L.Brake,-Step,Step);
    }
    inline double DriveEnginePitch(double SpeedFraction,double Range,const FDriveAudioLoad& Load)
    {
        return FMath::Clamp(.8+Range*FMath::Clamp(SpeedFraction,0.,1.)+.18*Load.Throttle-.12*Load.Brake,.65,2.8);
    }
    inline double DriveEngineVolume(double SpeedFraction,const FDriveAudioLoad& Load)
    {
        return .055+.085*FMath::Clamp(SpeedFraction,0.,1.)+.045*Load.Throttle;
    }
    inline bool SelectSurfaceSound(const FString& World,const FString& Vehicle,bool Ice,bool Mud,int32 Water,
        bool Grounded,double Speed,double Lateral,double Brake,ERaceSound& Out,double& Strength)
    {
        if(!Grounded||Vehicle==TEXT("V06")||World==TEXT("P11")||
           !FMath::IsFinite(Speed)||!FMath::IsFinite(Lateral)||!FMath::IsFinite(Brake)||Speed<450)return false;
        const bool Tracks=Vehicle==TEXT("V04")||Vehicle==TEXT("V08");
        if(Water>0||World==TEXT("P05"))Out=ERaceSound::Water;
        else if(Mud||World==TEXT("P03"))Out=ERaceSound::Mud;
        else if(Ice||World==TEXT("P02"))Out=ERaceSound::Ice;
        else if(Tracks)Out=ERaceSound::TrackRattle;
        else if(FMath::Abs(Lateral)>220||(Brake>.65&&Speed>900))Out=ERaceSound::TireSkid;
        else if(World==TEXT("P01")||World==TEXT("P04")||World==TEXT("P08")||World==TEXT("P10"))Out=ERaceSound::Gravel;
        else if(World==TEXT("P12"))Out=ERaceSound::Water;
        else return false;
        Strength=FMath::Clamp(.18+Speed/5000.+FMath::Abs(Lateral)/2200.,.18,.75);
        return true;
    }
    class FSurfaceAudioCadence
    {
        double Remaining=0;
    public:
        void Reset(){Remaining=0;}
        bool Ready(double Seconds)
        {
            if(!FMath::IsFinite(Seconds)||Seconds<=0||Seconds>.05)return false;
            Remaining=FMath::Max(0.,Remaining-Seconds);
            return Remaining<=0;
        }
        void MarkPlayed(){Remaining=.45;}
    };
}
