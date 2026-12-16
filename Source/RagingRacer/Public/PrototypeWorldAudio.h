#pragma once
#include "RaceAudioSynthesis.h"
namespace RagingRacer
{
    // Provisional original sound textures, not recorded weather or music.
    struct FWorldAudioProfile
    {
        int32 Seed;
        double Filter,NoiseMix,RumbleHz,ModulationHz,Gain;
    };
    inline bool ResolveWorldAudio(const FString& World,FWorldAudioProfile& Out)
    {
        const FWorldAudioProfile Profiles[]={
            {701,.028,.88,46,.5,.75}, // desert wind
            {702,.046,.95,62,1,.85},  // snow storm
            {703,.012,.65,38,.5,.60}, // swamp
            {704,.009,.58,28,.5,.85}, // volcanic rumble
            {705,.24,.98,44,1,.90},  // rain
            {706,.065,.95,52,1.5,1}, // strong wind
            {707,.085,.80,54,.5,.70}, // corrosive hiss
            {708,.015,.60,32,1,.65}, // stone rumble
            {709,.020,.76,76,1.5,.65}, // organic ambience
            {710,.040,.89,42,1,.72}, // canyon wind
            {711,.01,0,0,0,0}, // airless moon
            {712,.18,.85,60,.5,.80} // city rain and hum
        };
        for(int32 I=0;I<12;++I)
            if(World==FString::Printf(TEXT("P%02d"),I+1)){Out=Profiles[I];return true;}
        return false;
    }
    inline constexpr int32 WorldAudioSamples=2*RaceAudioSampleRate;
    inline bool MakeWorldAmbientSound(const FString& World,TArray<int16>& Out)
    {
        FWorldAudioProfile P;
        if(!ResolveWorldAudio(World,P))return false;
        TArray<int16> Samples;
        if(P.Gain==0){Out=MoveTemp(Samples);return true;}
        Samples.Reserve(WorldAudioSamples);
        FRandomStream Noise(P.Seed);
        double Smooth=0;
        for(int32 I=0;I<WorldAudioSamples;++I)
        {
            const double T=double(I)/RaceAudioSampleRate;
            Smooth+=(Noise.FRandRange(-1,1)-Smooth)*P.Filter;
            const double Rumble=.8*FMath::Sin(2*PI*P.RumbleHz*T)+.2*FMath::Sin(4*PI*P.RumbleHz*T);
            const double Gust=.72+.28*FMath::Sin(2*PI*P.ModulationHz*T);
            // Short edge fades eliminate discontinuities without a long gap.
            const double Edge=FMath::Min(1.,double(FMath::Min(I,WorldAudioSamples-1-I))/600.);
            const double Signal=(P.NoiseMix*Smooth+(1-P.NoiseMix)*Rumble)*Gust*Edge*P.Gain*.24;
            Samples.Add(static_cast<int16>(FMath::RoundToInt(FMath::Clamp(Signal,-1.,1.)*32767)));
        }
        Out=MoveTemp(Samples);return true;
    }
}
