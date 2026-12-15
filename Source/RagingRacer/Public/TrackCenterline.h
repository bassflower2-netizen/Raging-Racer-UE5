#pragma once
#include "GreyboxCourse.h"
namespace RagingRacer
{
    // Bounded planar polyline primitives, independent of the number of segments.
    inline bool TryCenterlineLookAhead(const TArray<FVector>& Points,const FVector& Position,
        double LookAhead,FVector& Out)
    {
        if(Points.Num()<2||Points.Num()>4096||Position.ContainsNaN()||!FMath::IsFinite(LookAhead)||LookAhead<0) return false;
        double Best=MAX_dbl,Along=0;
        int32 Segment=INDEX_NONE;
        for(int32 I=0;I<Points.Num()-1;++I)
        {
            if(Points[I].ContainsNaN()||Points[I+1].ContainsNaN()) return false;
            const FVector D=Points[I+1]-Points[I];
            const double L=D.Size2D();
            if(L<1) return false;
            const double T=FMath::Clamp((D.X*(Position.X-Points[I].X)+D.Y*(Position.Y-Points[I].Y))/(L*L),0.0,1.0);
            const double Dist=FVector::DistSquared2D(Position,Points[I]+D*T);
            if(Dist<Best){Best=Dist;Segment=I;Along=T*L;}
        }
        double Remaining=Along+LookAhead;
        for(int32 I=Segment;I<Points.Num()-1;++I)
        {
            const double L=FVector::Dist2D(Points[I],Points[I+1]);
            if(Remaining<=L){Out=FMath::Lerp(Points[I],Points[I+1],Remaining/L);return true;}
            Remaining-=L;
        }
        Out=Points.Last();return true;
    }
    inline FVector SafeCornerAim(const FGreyboxCourse& C,const FVector& Position,const FVector& Corner,
        const FVector& Beyond,double Speed)
    {
        if(Position.ContainsNaN()||Corner.ContainsNaN()||Beyond.ContainsNaN()||!FMath::IsFinite(Speed)) return Corner;
        if(FVector::Dist2D(Position,Corner)>850) return Corner;
        FVector Target;
        if(!TryCenterlineLookAhead({Position,Corner,Beyond},Position,FMath::Clamp(Speed*.45,400.0,750.0),Target))
            Target=Corner+(Beyond-Corner).GetSafeNormal2D()*400;
        for(int32 I=0;I<=8;++I)
            if(!C.IsClearRoadPosition(FMath::Lerp(Position,Target,I/8.0),130)) return Corner;
        return Target;
    }
}
