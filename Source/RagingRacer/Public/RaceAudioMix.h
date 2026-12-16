#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    enum class EAudioChannel:uint8 { Engine, Effects, Ambient, Music, Count };
    struct FRaceAudioMix
    {
        int32 Levels[4]={100,100,100,100};
        int32 Get(int32 I)const{return I>=0&&I<4?Levels[I]:0;}
        bool Set(int32 I,int32 Value)
        {
            if(I<0||I>=4||Value<0||Value>100)return false;
            Levels[I]=Value;return true;
        }
        double Gain(EAudioChannel Channel)const{return Get(static_cast<int32>(Channel))/100.;}
        void Adjust(int32 I,int32 Delta)
        {
            if(I>=0&&I<4)Levels[I]=FMath::Clamp(Levels[I]+FMath::Clamp(Delta,-100,100),0,100);
        }
    };
    inline double MixedRaceAudioGain(double Master,double DistanceGain,const FRaceAudioMix& Mix,EAudioChannel Channel)
    {
        if(!FMath::IsFinite(Master)||!FMath::IsFinite(DistanceGain))return 0.;
        return FMath::Clamp(Master,0.,1.)*FMath::Clamp(DistanceGain,0.,1.)*Mix.Gain(Channel);
    }
}
