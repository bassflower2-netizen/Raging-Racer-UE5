#pragma once
#include "TrackRoadGeometry.h"
namespace RagingRacer
{
    // Navigate along the physical ring, never grant checkpoint progress.
    inline bool ResolveDefinedRoute(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        int32 Gate,int64 Progress,const FVector& P,double Speed,bool WasRecovering,FVector& Out,bool& Recovering)
    {
        const auto& G=D.GetGateDistances();
        if(!G.IsValidIndex(Gate)||Progress<0||!FMath::IsFinite(Speed)||P.ContainsNaN())return false;
        double S=0,Offset=0,Fraction=0;
        if(!D.ProjectNearest(P,S,Offset)||Offset>1200)return false;
        const double Length=D.GetLength(),End=G[Gate];
        const double Before=End-450;
        const double ToBefore=FMath::Fmod(Before-S+Length,Length);
        const bool ValidSector=D.SectorFraction(Progress,Gate,P,Fraction);
        const double Behind=FMath::Fmod(End-S+Length,Length);
        Recovering=!ValidSector||(WasRecovering&&Behind<400);
        double Direction=1,Distance=FMath::Clamp(Speed*.55,450.0,750.0);
        if(Recovering)
        {
            Direction=ToBefore<=Length*.5?1:-1;
            Distance=FMath::Min(450.0,Direction>0?ToBefore:Length-ToBefore);
            if(Distance<50){Direction=1;Distance=450;Recovering=false;}
        }
        else Distance=FMath::Min(Distance,Behind+300);
        // Try progressively shorter chords so a bend cannot cut across the inner wall.
        for(int32 I=0;I<5;++I)
        {
            FVector Target,F;double W;
            if(!D.Sample(S+Direction*Distance,Target,F,W))return false;
            bool Clear=true;
            for(int32 J=0;J<=8;++J)
                if(!IsInsideRoad(Road,FMath::Lerp(P,Target,J/8.0),J==0?0:150)){Clear=false;break;}
            if(Clear){Out=Target;return true;}
            Distance*=.5;
        }
        return false;
    }
}
