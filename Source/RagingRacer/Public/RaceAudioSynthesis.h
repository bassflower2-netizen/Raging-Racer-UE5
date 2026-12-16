#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    enum class ERaceSound : uint8 { Engine, Forward, Rear, Special, Defense, Hit, Explosion, Respawn, Pickup, Countdown, Go, PositionGain, PositionLoss, FinalLap, Finish, Victory, TireSkid, Gravel, Mud, Water, Ice, TrackRattle, Collision, ActionEmpty, ActionBlocked };
    inline constexpr int32 RaceAudioSampleRate=24000;
    inline constexpr int32 RaceSoundCount=25;

    // Original, deterministic placeholder synthesis. Mono signed 16-bit PCM.
    inline bool MakeRaceSound(ERaceSound Sound,TArray<int16>& Out)
    {
        const int32 Index=static_cast<int32>(Sound);
        if(Index<0||Index>=RaceSoundCount)return false;
        const double Durations[]={.5,.20,.16,.30,.24,.12,.65,.32,.18,.12,.28,.22,.22,.45,.48,.75,.32,.28,.32,.32,.30,.28,.25,.10,.14};
        const double Frequencies[]={80,155,100,280,420,190,55,360,660,440,880,540,660,600,480,660,920,95,65,320,1250,125,85,180,360};
        const double Sweeps[]={0,-95,-35,400,-160,-80,-30,420,440,0,0,360,-340,240,100,440,-210,-40,-20,-180,-360,-25,-50,-65,-180};
        const double Duration=Durations[Index];
        const int32 Count=FMath::RoundToInt(Duration*RaceAudioSampleRate);
        TArray<int16> Samples;Samples.Reserve(Count);
        FRandomStream Noise(5100+Index);
        for(int32 I=0;I<Count;++I)
        {
            const double T=double(I)/RaceAudioSampleRate, A=T/Duration;
            const double Phase=2*PI*(Frequencies[Index]*T+.5*Sweeps[Index]*T*A);
            double Signal=.65*FMath::Sin(Phase)+.22*FMath::Sin(2*Phase);
            if(Sound==ERaceSound::Engine)
            {
                // Integer cycles in the half-second buffer for a seamless loop.
                Signal=.58*FMath::Sin(Phase)+.22*FMath::Sin(2*Phase)+.12*FMath::Sin(3*Phase);
            }
            else
            {
                if(Sound==ERaceSound::Explosion||Sound==ERaceSound::Hit||Sound==ERaceSound::Forward||Sound==ERaceSound::Rear)
                    Signal=.55*Signal+.45*Noise.FRandRange(-1,1);
                if(Index>=static_cast<int32>(ERaceSound::TireSkid)&&Index<=static_cast<int32>(ERaceSound::Collision))
                {
                    const double NoiseMix[]={.30,.80,.85,.75,.42,.55,.72};
                    const double Mix=NoiseMix[Index-static_cast<int32>(ERaceSound::TireSkid)];
                    Signal=(1.-Mix)*Signal+Mix*Noise.FRandRange(-1,1);
                    if(Sound==ERaceSound::TrackRattle)
                        Signal*=.65+.35*FMath::Sin(2*PI*24*T);
                }
                if(Sound==ERaceSound::ActionEmpty)
                    Signal=.65*FMath::Sin(Phase)+.18*FMath::Sin(3*Phase);
                else if(Sound==ERaceSound::ActionBlocked)
                    Signal*=.65+.35*FMath::Sin(2*PI*22*T);
                const double Envelope=FMath::Min(1.0,T/.008)*FMath::Square(1-A);
                Signal*=Envelope;
            }
            Samples.Add(static_cast<int16>(FMath::RoundToInt(FMath::Clamp(Signal*.38,-1.0,1.0)*32767)));
        }
        Out=MoveTemp(Samples);return true;
    }
}
