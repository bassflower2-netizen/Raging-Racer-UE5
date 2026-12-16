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
    struct FWeatherMotionProfile
    {
        double Sway,Period,SizeVariation;
    };
    inline FWeatherMotionProfile WeatherMotion(EWeatherKind Kind)
    {
        using K=EWeatherKind;
        switch(Kind)
        {
            case K::Dust:return {45,3.8,.22};
            case K::Snow:return {65,4.6,.24};
            case K::Mist:return {35,6.0,.22};
            case K::Embers:return {30,3.0,.30};
            case K::Rain:return {8,2.4,.15};
            case K::Gust:return {24,2.8,.18};
            case K::AcidMist:return {40,5.5,.20};
            case K::Grit:return {22,3.4,.25};
            case K::Spores:return {48,5.0,.28};
            default:return {0,4,0};
        }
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
        const auto M=WeatherMotion(P.Kind);
        const double Phase=2*PI*(FMath::Fmod(Time,M.Period)/M.Period+double(Index%17)/17.);
        const double X=double((Index*977+137)%3200)+P.Velocity.X*Time+M.Sway*FMath::Sin(Phase);
        const double Y=double((Index*619+853)%3200)+P.Velocity.Y*Time+M.Sway*FMath::Sin(Phase+PI*.5);
        const double Z=double((Index*137+59)%480)+P.Velocity.Z*Time+M.Sway*.2*FMath::Sin(Phase+PI*.25);
        const FVector Result(Focus.X+WeatherWrap(X-Focus.X+WeatherSpan*.5,WeatherSpan)-WeatherSpan*.5,
            Focus.Y+WeatherWrap(Y-Focus.Y+WeatherSpan*.5,WeatherSpan)-WeatherSpan*.5,
            160+WeatherWrap(Z,WeatherHeight));
        if(Result.ContainsNaN())return false;
        Out=Result;return true;
    }
    struct FWeatherParticlePose
    {
        FVector Position,Size,Direction;
    };
    inline bool SampleWeatherPose(const FWeatherProfile& P,int32 Index,double Time,
        const FVector& Focus,FWeatherParticlePose& Out)
    {
        FVector Position;
        if(!SampleWeatherParticle(P,Index,Time,Focus,Position)||P.Size.ContainsNaN()||
            P.Size.X<=0||P.Size.Y<=0||P.Size.Z<=0)return false;
        const auto M=WeatherMotion(P.Kind);
        const double Phase=2*PI*(FMath::Fmod(Time,M.Period)/M.Period+double(Index%17)/17.);
        const double Individual=1.+M.SizeVariation*FMath::Sin(Phase);
        // Fade size smoothly at lattice boundaries, so recycling particles
        // does not cause a full-size streak to jump across the view.
        const double XY=FMath::Max(FMath::Abs(Position.X-Focus.X),FMath::Abs(Position.Y-Focus.Y));
        const double Height=Position.Z-160.;
        const double Border=FMath::Min(FMath::Clamp((WeatherSpan*.5-XY)/220.,0.,1.),
            FMath::Clamp(FMath::Min(Height,WeatherHeight-Height)/55.,0.,1.));
        FVector Size=P.Size;
        if(P.Kind==EWeatherKind::Rain)Size={42,3,3};
        const FVector Direction=P.Velocity+FVector(M.Sway*FMath::Sin(Phase+PI*.5),M.Sway*FMath::Sin(Phase),0);
        Out={Position,Size*(Individual*(.05+.95*Border)),Direction};
        return true;
    }
}
