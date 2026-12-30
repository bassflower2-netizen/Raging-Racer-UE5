#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    // Fixed world-aligned map: +X up, +Y right. Uniform scale preserves shape.
    struct FMinimapProjection
    {
        FVector2D WorldCenter=FVector2D::ZeroVector;
        FVector2D ScreenCenter=FVector2D::ZeroVector;
        FVector2D HalfExtent=FVector2D::ZeroVector;
        double Scale=0;

        static bool Build(const TArray<FVector>& Nodes,const FVector2D& Center,
            const FVector2D& Size,FMinimapProjection& Out)
        {
            if(Nodes.Num()<3 || Center.ContainsNaN() || Size.ContainsNaN() ||
                Size.X<=0 || Size.Y<=0)return false;
            FVector2D Min(MAX_dbl,MAX_dbl),Max(-MAX_dbl,-MAX_dbl);
            for(const auto& P:Nodes)
            {
                if(P.ContainsNaN())return false;
                Min.X=FMath::Min(Min.X,P.X);Min.Y=FMath::Min(Min.Y,P.Y);
                Max.X=FMath::Max(Max.X,P.X);Max.Y=FMath::Max(Max.Y,P.Y);
            }
            const FVector2D Span=Max-Min;
            if(Span.X<1 || Span.Y<1)return false;
            FMinimapProjection Candidate;
            Candidate.WorldCenter=(Min+Max)*.5;
            Candidate.ScreenCenter=Center;
            Candidate.HalfExtent=Size*.5;
            Candidate.Scale=FMath::Min(Size.X/Span.Y,Size.Y/Span.X);
            if(!FMath::IsFinite(Candidate.Scale)||Candidate.Scale<=0)return false;
            Out=Candidate;
            return true;
        }

        bool Project(const FVector& P,FVector2D& Out) const
        {
            if(P.ContainsNaN() || Scale<=0)return false;
            const FVector2D D((P.Y-WorldCenter.Y)*Scale,-(P.X-WorldCenter.X)*Scale);
            if(D.ContainsNaN() || FMath::Abs(D.X)>HalfExtent.X+.01 || FMath::Abs(D.Y)>HalfExtent.Y+.01)return false;
            Out=ScreenCenter+D;
            return true;
        }

        // The local player may leave the map's authored road extents. Keep a
        // clearly marked approximate edge position along the actual world
        // bearing; ordinary markers and track geometry still use Project().
        bool ProjectPlayerMarker(const FVector& P,double Inset,FVector2D& Out,bool& bClamped) const
        {
            if(P.ContainsNaN()||WorldCenter.ContainsNaN()||ScreenCenter.ContainsNaN()||HalfExtent.ContainsNaN()||
                !FMath::IsFinite(Scale)||Scale<=0.||!FMath::IsFinite(Inset)||Inset<0.||
                Inset>=HalfExtent.X||Inset>=HalfExtent.Y)return false;
            FVector2D Exact;
            if(Project(P,Exact))
            {
                if(Exact.ContainsNaN())return false;
                Out=Exact;bClamped=false;return true;
            }
            const FVector2D D((P.Y-WorldCenter.Y)*Scale,-(P.X-WorldCenter.X)*Scale);
            if(D.ContainsNaN())return false;
            double T=1.;
            if(FMath::Abs(D.X)>HalfExtent.X-Inset)T=FMath::Min(T,(HalfExtent.X-Inset)/FMath::Abs(D.X));
            if(FMath::Abs(D.Y)>HalfExtent.Y-Inset)T=FMath::Min(T,(HalfExtent.Y-Inset)/FMath::Abs(D.Y));
            const FVector2D Edge=ScreenCenter+D*T;
            if(!FMath::IsFinite(T)||T<=0.||Edge.ContainsNaN())return false;
            Out=Edge;bClamped=true;return true;
        }
    };
}
