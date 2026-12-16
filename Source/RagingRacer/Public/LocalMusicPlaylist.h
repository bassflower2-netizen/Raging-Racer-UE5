#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    inline constexpr int32 MusicFileLimit=128*1024*1024;
    inline constexpr int32 MusicTrackLimit=64;
    struct FMusicWaveInfo
    {
        int32 SampleRate=0,Channels=0,DataOffset=0,DataBytes=0;
        double Duration()const
        {return SampleRate>0&&Channels>0?double(DataBytes)/(2.*Channels*SampleRate):0.;}
    };
    // Read only uncompressed little-endian 16-bit RIFF PCM. Never trust a
    // declared chunk size or allocate from unvalidated file metadata.
    inline bool ParseLocalMusicWave(const TArray<uint8>& Bytes,FMusicWaveInfo& Out)
    {
        if(Bytes.Num()<44||Bytes.Num()>MusicFileLimit)return false;
        const auto Tag=[&](int64 I,const char* S)
        {
            return I>=0&&I+4<=Bytes.Num()&&Bytes[int32(I)]==uint8(S[0])&&Bytes[int32(I+1)]==uint8(S[1])&&
                Bytes[int32(I+2)]==uint8(S[2])&&Bytes[int32(I+3)]==uint8(S[3]);
        };
        const auto U16=[&](int64 I)->int64{return int64(Bytes[int32(I)])+256LL*Bytes[int32(I+1)];};
        const auto U32=[&](int64 I)->int64{return U16(I)+65536LL*U16(I+2);};
        if(!Tag(0,"RIFF")||!Tag(8,"WAVE"))return false;
        const int64 End=8+U32(4);
        if(End<44||End>Bytes.Num())return false;
        FMusicWaveInfo Info;
        bool Format=false,Data=false;
        int64 Pos=12;
        int32 Chunks=0;
        while(Pos<End)
        {
            if(++Chunks>4096||End-Pos<8)return false;
            const int64 Size=U32(Pos+4),Start=Pos+8,Next=Start+Size+(Size%2);
            if(Next>End)return false;
            if(Tag(Pos,"fmt "))
            {
                if(Format||Size<16||U16(Start)!=1||U16(Start+14)!=16)return false;
                const int64 Channels=U16(Start+2),Rate=U32(Start+4);
                if((Channels!=1&&Channels!=2)||Rate<22050||Rate>48000||
                    U16(Start+12)!=Channels*2||U32(Start+8)!=Rate*Channels*2)return false;
                Info.Channels=int32(Channels);Info.SampleRate=int32(Rate);Format=true;
            }
            else if(Tag(Pos,"data"))
            {
                if(Data||Size==0)return false;
                Info.DataOffset=int32(Start);Info.DataBytes=int32(Size);Data=true;
            }
            Pos=Next;
        }
        if(!Format||!Data||Info.DataBytes%(Info.Channels*2)!=0||Info.Duration()<.1||Info.Duration()>600)return false;
        Out=Info;return true;
    }
    inline int32 NextLocalMusicIndex(int32 Index,int32 Count)
    {
        if(Count<1||Count>MusicTrackLimit||Index<0||Index>=Count)return INDEX_NONE;
        return (Index+1)%Count;
    }
}
