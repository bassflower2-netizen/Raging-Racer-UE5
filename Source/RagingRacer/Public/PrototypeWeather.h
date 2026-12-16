#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    enum class EWeatherKind:uint8 { Dust, Snow, Mist, Embers, Rain, Gust, AcidMist, Grit, Spores, None };
    struct FWeatherProfile
    {
        EWeatherKind Kind;
        int32 Count;
        FVector Color,Size,Velocity;
    };
    inline constexpr int32 WeatherLimit=96;
    inline constexpr double WeatherSpan=3200.0,WeatherHeight=480.0,WeatherPeriod=120.0;
    inline bool ResolvePrototypeWeather(const FString& World,FWeatherProfile& Out)
    {
        using K=EWeatherKind;
        const FWeatherProfile Profiles[]={
            {K::Dust,64,{.84,.64,.37},{19,6,3},{420,80,8}},
            {K::Snow,96,{.91,.96,1},{7,7,7},{230,-100,-85}},
            {K::Mist,48,{.55,.65,.38},{16,9,4},{65,40,12}},
            {K::Embers,64,{1,.38,.07},{5,5,8},{70,35,110}},
            {K::Rain,96,{.48,.78,.88},{22,3,18},{110,35,-720}},
            {K::Gust,64,{.75,.87,.96},{38,4,3},{640,130,0}},
            {K::AcidMist,64,{.67,.88,.18},{12,8,5},{110,-45,35}},
            {K::Grit,48,{.66,.53,.42},{8,6,5},{150,35,-25}},
            {K::Spores,72,{.72,.38,.78},{9,9,9},{45,65,45}},
            {K::Dust,64,{.89,.59,.36},{18,5,3},{300,-110,5}},
            {K::None,0,{0,0,0},{1,1,1},{0,0,0}},
            {K::Rain,96,{.63,.66,.92},{19,3,17},{85,-35,-650}}
        };
        for(int32 I=0;I<12;++I)
            if(World==FString::Printf(TEXT("P%02d"),I+1)){Out=Profiles[I];return true;}
        return false;
    }
    inline double WeatherWrap(double V,double Range)
    {double X=FMath::Fmod(V,Range);return X<0?X+Range:X;}
    // Deterministic wrapped world lattice near the player. Only the bounded
    // visual window follows the player; never supplies physics or hit events.
    inline bool SampleWeatherParticle(const FWeatherProfile& P,int32 Index,
        double Time,const FVector& Focus,FVector& Out)
    {
        if(Index<0||Index>=P.Count||P.Count>WeatherLimit||!FMath::IsFinite(Time)||Time<0||
            Time>1000000000.0||Focus.ContainsNaN()||P.Velocity.ContainsNaN())return false;
        const double X=double((Index*977+137)%3200)+P.Velocity.X*Time;
        const double Y=double((Index*619+853)%3200)+P.Velocity.Y*Time;
        const double Z=double((Index*137+59)%480)+P.Velocity.Z*Time;
        const FVector Result(Focus.X+WeatherWrap(X-Focus.X+WeatherSpan*.5,WeatherSpan)-WeatherSpan*.5,
            Focus.Y+WeatherWrap(Y-Focus.Y+WeatherSpan*.5,WeatherSpan)-WeatherSpan*.5,
            160+WeatherWrap(Z,WeatherHeight));
        if(Result.ContainsNaN())return false;
        Out=Result;return true;
    }
}
