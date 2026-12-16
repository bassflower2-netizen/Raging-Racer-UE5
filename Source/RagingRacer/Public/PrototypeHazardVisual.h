#pragma once
#include "CombatDispatch.h"
namespace RagingRacer
{
    enum class EHazardVisualShape:uint8 { Box, Sphere, Cylinder, Cone };
    struct FHazardVisualProfile
    {
        EHazardVisualShape Shape;
        FVector Color,Size,AccentColor;
        double AccentWidth;
    };
    inline bool ResolveHazardVisual(EHazardProfile Kind,FHazardVisualProfile& Out)
    {
        using S=EHazardVisualShape;
        const FHazardVisualProfile Profiles[]={
            {S::Box,{.58,.60,.63},{120,120,12},{.92,.76,.34},55},
            {S::Cone,{.38,.75,1},{90,90,60},{.75,.95,1},36},
            {S::Sphere,{.12,.10,.08},{220,220,6},{.43,.30,.15},85},
            {S::Cylinder,{.33,.26,.23},{100,100,50},{1,.35,.12},45},
            {S::Cylinder,{.30,.24,.63},{100,100,25},{.68,.56,1},52},
            {S::Sphere,{.29,.70,.09},{200,200,8},{.75,1,.20},76},
            {S::Cylinder,{.32,.30,.38},{140,140,50},{.69,.34,.95},62},
            {S::Sphere,{.30,.55,.18},{260,260,20},{.76,.39,.86},85},
            {S::Box,{.62,.49,.32},{210,210,10},{.88,.85,.67},75},
            {S::Cylinder,{.43,.57,.72},{160,160,35},{.65,.90,1},72},
            {S::Sphere,{.64,.18,.05},{250,250,18},{1,.67,.12},95}
        };
        const int32 I=static_cast<int32>(Kind);
        if(I<0||I>=11)return false;
        Out=Profiles[I];return true;
    }
    struct FHazardVisualPose
    {
        FVector AccentSize,AccentOffset;
        double AccentYaw;
    };
    inline bool SampleHazardVisual(const FHazardVisualProfile& P,double Age,double ArmTime,FHazardVisualPose& Out)
    {
        if(!FMath::IsFinite(Age)||Age<0||!FMath::IsFinite(ArmTime)||ArmTime<0||
            !FMath::IsFinite(P.AccentWidth)||P.AccentWidth<=0||P.Size.ContainsNaN()||P.Size.Z<=0)return false;
        const bool Armed=Age>=ArmTime;
        const double Phase=2*PI*FMath::Fmod(Age,1.8)/1.8;
        const double Scale=Armed?1.+.12*FMath::Sin(Phase):.55;
        const double Width=P.AccentWidth*Scale;
        Out={{Width,Width*.48,5.},{0,0,P.Size.Z*.5+4.},FMath::Fmod(Age,6.)*60.};
        return true;
    }
}
