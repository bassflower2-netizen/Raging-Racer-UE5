#pragma once
#include "PrototypeWorldScenery.h"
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
    struct FWorldFillPlacement { FVector Center; double Radius; };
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
