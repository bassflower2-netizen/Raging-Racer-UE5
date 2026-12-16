#pragma once
#include "PrototypeWorldScenery.h"
#include "RaceDirectorState.h"
namespace RagingRacer
{
    // Provisional art direction only. No gameplay or visibility checks depend on this.
    struct FWorldLightProfile
    {
        FVector Sun,Fill,Fog;
        double SunIntensity,Pitch,Yaw,FillIntensity,FogDensity,FogOpacity;
    };
    inline bool ResolveWorldLighting(const FString& World,FWorldLightProfile& Out)
    {
        const FWorldLightProfile Profiles[]={
            {{1,.85,.66},{1,.89,.73},{.65,.43,.23},4.6,-58,-35,4000,.006,.07},
            {{.76,.88,1},{.83,.93,1},{.64,.77,.91},4.3,-50,20,4400,.011,.10},
            {{.87,.94,.71},{.70,.89,.62},{.35,.43,.25},3.6,-64,-80,4600,.012,.12},
            {{1,.65,.43},{1,.48,.28},{.39,.19,.12},3.8,-48,42,4800,.010,.10},
            {{.80,.94,1},{.63,.88,.94},{.28,.53,.63},4.2,-67,-15,4200,.009,.08},
            {{.86,.94,1},{.72,.87,1},{.52,.64,.78},4.6,-60,70,4100,.007,.08},
            {{.92,.98,.69},{.80,.94,.48},{.44,.52,.20},3.6,-55,-55,4700,.012,.12},
            {{1,.87,.72},{.91,.73,.60},{.38,.29,.26},4.1,-43,95,4400,.007,.08},
            {{.85,.78,1},{.66,.94,.72},{.32,.24,.42},3.5,-70,-105,4800,.010,.10},
            {{1,.77,.54},{1,.85,.65},{.56,.31,.16},4.7,-47,-30,4200,.008,.08},
            {{.91,.95,1},{.78,.85,1},{0,0,0},4.8,-52,115,3900,0,0},
            {{.74,.84,1},{.86,.68,.94},{.23,.25,.40},3.4,-65,155,4900,.009,.09}
        };
        for(int32 I=0;I<12;++I)
            if(World==FString::Printf(TEXT("P%02d"),I+1)){Out=Profiles[I];return true;}
        return false;
    }
    inline constexpr int32 WorldFillCount=4;
    struct FWorldLightAccent
    {
        FVector Tint;
        double Mix=0,Amplitude=0,Period=20;
    };
    inline bool ResolveWorldLightAccent(const FString& World,FWorldLightAccent& Out)
    {
        // Slow, subtle local fill variation, no flashing or changes to sun/fog.
        const FWorldLightAccent Profiles[]={
            {{1,.72,.40},.25,.04,22},
            {{.55,.80,1},.30,.04,18},
            {{.50,.75,.32},.30,.05,24},
            {{1,.28,.08},.38,.08,16},
            {{.32,.82,.95},.30,.06,18},
            {{.48,.72,1},.25,.05,20},
            {{.65,1,.20},.32,.05,24},
            {{.92,.56,.30},.28,.03,26},
            {{.75,.30,.95},.35,.06,20},
            {{1,.55,.25},.25,.04,22},
            {{.78,.85,1},0,0,20},
            {{.38,.65,1},.35,.05,18}
        };
        for(int32 I=0;I<12;++I)
            if(World==FString::Printf(TEXT("P%02d"),I+1)){Out=Profiles[I];return true;}
        return false;
    }
    inline FVector WorldFillTint(const FWorldLightProfile& Base,const FWorldLightAccent& Accent,int32 Index)
    {
        if(Index<0||Index>=WorldFillCount||Index%2==0)return Base.Fill;
        return Base.Fill+(Accent.Tint-Base.Fill)*FMath::Clamp(Accent.Mix,0.,.40);
    }
    inline double WorldFillIntensity(const FWorldLightProfile& Base,const FWorldLightAccent& Accent,int32 Index,double Time)
    {
        if(Index<0||Index>=WorldFillCount||!FMath::IsFinite(Time)||Time<0||
            !FMath::IsFinite(Accent.Period)||Accent.Period<12||
            !FMath::IsFinite(Accent.Amplitude))return Base.FillIntensity;
        const double Phase=2*PI*(FMath::Fmod(Time,Accent.Period)/Accent.Period+Index*.25);
        return Base.FillIntensity*(1.+FMath::Clamp(Accent.Amplitude,0.,.08)*FMath::Sin(Phase));
    }
    enum class EStartZoneLight:uint8 { Off, Red, Green, Neutral, Finish };
    struct FStartZoneLight
    {
        EStartZoneLight State=EStartZoneLight::Off;
        FVector Tint=FVector::ZeroVector;
        double Intensity=0;
    };
    inline FStartZoneLight ReadStartZoneLight(const FRaceDirectorState& Race)
    {
        switch(Race.GetPhase())
        {
            case ERacePhase::Countdown:return {EStartZoneLight::Red,{1.,.08,.04},2200.};
            case ERacePhase::Running:
                if(Race.GetElapsed()<1.25)return {EStartZoneLight::Green,{.10,1.,.25},2400.};
                return {EStartZoneLight::Neutral,{.35,.80,1.},1000.};
            case ERacePhase::Finished:return {EStartZoneLight::Finish,{.20,.85,1.},1800.};
            default:return {};
        }
    }
    struct FWorldFillPlacement { FVector Center; double Radius; };
    inline bool BuildStartZoneLightPlan(const FTrackDefinition& Track,TArray<FWorldFillPlacement>& Out)
    {
        const auto Gates=Track.Gates();
        if(Gates.Num()<2||!Gates[0].IsValid())return false;
        const auto& G=Gates[0];
        const FVector Side=FVector::CrossProduct(FVector::UpVector,G.Forward);
        TArray<FWorldFillPlacement> Plan;
        for(double Sign:{-1.,1.})
            Plan.Add({G.Center+Side*(Sign*G.HalfWidth*.65)+FVector(0,0,500),
                FMath::Clamp(G.HalfWidth*1.8,850.,2400.)});
        Out=MoveTemp(Plan);return true;
    }
    inline bool BuildWorldFillPlan(const FTrackDefinition& Track,TArray<FWorldFillPlacement>& Out)
    {
        const double Length=Track.GetLength();
        if(!FMath::IsFinite(Length)||Length<=0)return false;
        TArray<FWorldFillPlacement> R;
        const double Radius=FMath::Clamp(Length/8.0,4000.0,12000.0);
        for(int32 I=0;I<WorldFillCount;++I)
        {
            FVector P,F;double W;
            if(!Track.Sample((I+.5)*Length/WorldFillCount,P,F,W))return false;
            R.Add({P+FVector(0,0,1100),Radius});
        }
        Out=MoveTemp(R);return true;
    }
}
