#pragma once
#include "DefinedEnvironmentZones.h"
namespace RagingRacer
{
    // Cosmetic surface accents, never used for driving or collision.
    struct FTrackFinishProfile
    {
        FVector EdgeTint,CenterTint,SurfaceAccent;
        double Roughness,Metallic,AccentLength,AccentWidth;
    };
    inline bool ResolveTrackFinish(const FString& World,FTrackFinishProfile& Out)
    {
        const FTrackFinishProfile Profiles[]={
            {{.92,.76,.48},{.91,.73,.36},{.31,.23,.15},.92,.02,180,36},
            {{.70,.96,1},{.93,.95,.98},{.37,.52,.65},.24,.08,240,30},
            {{.82,.91,.50},{.92,.81,.45},{.26,.20,.12},.94,.01,150,55},
            {{1,.70,.38},{1,.82,.39},{.25,.19,.16},.85,.08,140,38},
            {{.60,.95,.96},{.85,.98,.89},{.24,.36,.38},.22,.06,220,48},
            {{.76,.92,1},{.84,.93,1},{.36,.41,.47},.48,.35,210,28},
            {{.85,1,.46},{.92,.96,.58},{.30,.35,.19},.55,.06,160,50},
            {{.96,.79,.55},{.94,.82,.65},{.35,.30,.27},.90,.12,130,45},
            {{.73,.98,.55},{.90,.92,.58},{.24,.30,.20},.82,.02,170,42},
            {{1,.78,.46},{.97,.83,.50},{.46,.32,.20},.95,.01,180,40},
            {{.90,.94,1},{.89,.94,1},{.46,.48,.53},.87,.15,200,30},
            {{.55,.88,1},{.84,.95,1},{.22,.27,.35},.18,.22,230,25}
        };
        for(int32 I=0;I<12;++I)if(World==FString::Printf(TEXT("P%02d"),I+1)){Out=Profiles[I];return true;}
        return false;
    }
    struct FSurfaceAccent
    {
        FVector Center,Forward,Size;
    };
    inline constexpr int32 SurfaceAccentLimit=128;
    inline bool BuildSurfaceAccents(const FTrackDefinition& Track,const FTrackRoadPlan& Road,
        const TArray<FDefinedEnvironmentZone>& Zones,const FTrackFinishProfile& Profile,TArray<FSurfaceAccent>& Out)
    {
        const double Length=Track.GetLength();
        if(!FMath::IsFinite(Length)||Length<=0||Road.Vertices.IsEmpty()||
            !ValidateDefinedZones(Track,Zones)||!FMath::IsFinite(Profile.AccentLength)||
            !FMath::IsFinite(Profile.AccentWidth)||Profile.AccentLength<=0||Profile.AccentLength>250||
            Profile.AccentWidth<=0||Profile.AccentWidth>60)return false;
        TArray<FSurfaceAccent> Marks;
        const double Spacing=FMath::Max(900.,Length/64.);
        for(double S=Spacing*.5;S<Length;S+=Spacing)
        {
            bool Skip=false;
            for(double Gate:Track.GetGateDistances())
            {
                const double Delta=FMath::Abs(S-Gate);
                if(FMath::Min(Delta,Length-Delta)<850){Skip=true;break;}
            }
            for(const auto& Zone:Zones)
                if(S>=Zone.Start-250&&S<=Zone.End+250){Skip=true;break;}
            if(Skip)continue;
            FVector P,F;double Width=0;
            if(!Track.Sample(S,P,F,Width)||Width<350)continue;
            const FVector Side=FVector::CrossProduct(FVector::UpVector,F);
            for(double Sign:{-1.,1.})
            {
                const FVector Center=P+Side*(Sign*Width*.72)-FVector(0,0,119);
                bool Fits=true;
                for(double A:{-1.,1.})for(double B:{-1.,1.})
                    Fits &= IsInsideRoad(Road,Center+F*(A*Profile.AccentLength*.5)+Side*(B*Profile.AccentWidth*.5),70.);
                if(Fits&&Marks.Num()<SurfaceAccentLimit)
                    Marks.Add({Center,F,{Profile.AccentLength,Profile.AccentWidth,1.}});
            }
        }
        Out=MoveTemp(Marks);return true;
    }
}
