#pragma once
#include "GreyboxCourse.h"
namespace RagingRacer
{
    // Project only onto the current ordered sector of the rectangular ring.
    // Fraction is a ranking tiebreaker, never a gate or lap credit.
    inline bool TrySectorFraction(const FGreyboxCourse& C,int64 Progress,int32 NextGate,
        const FVector& Position,double& Out)
    {
        if(Position.ContainsNaN()||Progress<0||NextGate<0||NextGate>=4||
            !C.IsClearRoadPosition(Position,0)||C.Width<=2000||C.Height<=0) return false;
        const double W=C.Width,H=C.Height;
        const double Perimeter=2*(W+H);
        const double GateS[]={2000,W+.4*H,W+H+.4*W,2*W+H+.4*H};
        const double Start=Progress==0?0:GateS[(NextGate+3)%4];
        double End=GateS[NextGate];
        if(End<=Start) End+=Perimeter;
        const FVector A[]={FVector(0,0,120),FVector(W,0,120),FVector(W,H,120),FVector(0,H,120)};
        const FVector B[]={A[1],A[2],A[3],A[0]};
        const double Base[]={0,W,W+H,2*W+H};
        double Best=MAX_dbl,BestS=0;
        for(int32 I=0;I<4;++I)
        {
            const FVector D=B[I]-A[I];
            const double Len=D.Size2D();
            const double T=FMath::Clamp(FVector::DotProduct(Position-A[I],D)/(Len*Len),0.0,1.0);
            const FVector Q=A[I]+D*T;
            const double Dist=FVector::DistSquared2D(Q,Position);
            const double S=Base[I]+T*Len;
            for(int32 Wrap=0;Wrap<=1;++Wrap)
            {
                const double U=S+Wrap*Perimeter;
                if(U<Start-1||U>End+1||Dist>FMath::Square(650.0)) continue;
                if(Dist<Best){Best=Dist;BestS=U;}
            }
        }
        if(Best==MAX_dbl) return false;
        Out=FMath::Clamp((BestS-Start)/(End-Start),0.0,.999999);
        return true;
    }
}
