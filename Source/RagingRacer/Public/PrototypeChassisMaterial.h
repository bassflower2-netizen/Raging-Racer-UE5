#pragma once
#include "PrototypeChassisVisual.h"
namespace RagingRacer
{
    // Provisional art profiles, shared by race geometry and garage schematic.
    // Scalars are requests only, used if the existing material exposes them.
    struct FChassisFinish
    {
        FVector Tint;
        double Roughness,Metallic;
    };
    struct FChassisFinishProfile
    {
        FVector Glass,Metal,Dark;
        double BodyRoughness,BodyMetallic;
    };
    inline bool ResolveChassisFinishProfile(const FString& Vehicle,FChassisFinishProfile& Out)
    {
        const FChassisFinishProfile Profiles[]={
            {{.20,.32,.36},{.69,.67,.61},{.075,.055,.04},.80,.12},
            {{.22,.47,.65},{.63,.72,.83},{.10,.14,.18},.32,.30},
            {{.12,.22,.15},{.38,.42,.33},{.075,.085,.055},.88,.08},
            {{.19,.12,.10},{.35,.32,.30},{.065,.055,.05},.72,.24},
            {{.08,.40,.48},{.29,.43,.48},{.045,.085,.10},.25,.25},
            {{.24,.49,.69},{.66,.72,.80},{.12,.16,.21},.38,.72},
            {{.20,.37,.22},{.39,.45,.34},{.09,.11,.08},.62,.12},
            {{.18,.24,.31},{.66,.39,.19},{.09,.09,.10},.64,.55},
            {{.22,.36,.25},{.42,.45,.42},{.10,.065,.13},.58,.22},
            {{.29,.22,.16},{.52,.46,.39},{.11,.075,.05},.84,.12},
            {{.21,.33,.52},{.70,.73,.77},{.12,.13,.16},.46,.40},
            {{.24,.20,.43},{.36,.41,.54},{.055,.065,.11},.24,.48}
        };
        for(int32 I=0;I<12;++I)if(Vehicle==VehicleLoadouts[I].VehicleId){Out=Profiles[I];return true;}
        return false;
    }
    inline FChassisFinish ChassisPartFinish(const FPrototypeChassis& C,const FChassisFinishProfile& P,EChassisColor Color)
    {
        using K=EChassisColor;
        switch(Color)
        {
            case K::Body:return {C.MainColor,P.BodyRoughness,P.BodyMetallic};
            case K::Accent:return {C.AccentColor,FMath::Max(.25,P.BodyRoughness-.12),P.BodyMetallic};
            case K::Glass:return {P.Glass,.18,.12}; // opaque tinted glass proxy
            case K::Metal:return {P.Metal,.36,.82};
            case K::Dark:return {P.Dark,.90,.04};
            case K::Headlamp:return {{.92,.96,1.},.22,.10};
            case K::Taillamp:return {{.95,.055,.025},.22,.10};
            default:return {{1,1,1},.55,.05};
        }
    }
}
