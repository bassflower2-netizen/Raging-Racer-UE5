#pragma once
#include "TrackDefinition.h"
namespace RagingRacer
{
    // Geometry plan in local UE centimetres. Road top is 120 cm below
    // the centreline (the existing fixture's nominal pawn centre).
    struct FTrackRoadPlan
    {
        TArray<FVector> Vertices;
        TArray<int32> Triangles;
        TArray<FVector> LeftEdge,RightEdge;
    };
    inline double CrossXY(const FVector& A,const FVector& B){return A.X*B.Y-A.Y*B.X;}
    inline bool EdgesIntersect(const FVector& A,const FVector& B,const FVector& C,const FVector& D)
    {
        const double X=CrossXY(B-A,C-A),Y=CrossXY(B-A,D-A);
        const double U=CrossXY(D-C,A-C),V=CrossXY(D-C,B-C);
        if(FMath::Max(A.X,B.X)<FMath::Min(C.X,D.X)||FMath::Max(C.X,D.X)<FMath::Min(A.X,B.X)||
            FMath::Max(A.Y,B.Y)<FMath::Min(C.Y,D.Y)||FMath::Max(C.Y,D.Y)<FMath::Min(A.Y,B.Y))return false;
        return ((X<=0&&Y>=0)||(X>=0&&Y<=0))&&((U<=0&&V>=0)||(U>=0&&V<=0));
    }
    inline bool BuildTrackRoadPlan(const FTrackDefinition& Definition,FTrackRoadPlan& Out)
    {
        const auto& N=Definition.GetNodes();
        const auto& W=Definition.GetHalfWidths();
        const int32 Count=N.Num();
        if(Count<3||W.Num()!=Count)return false;
        FTrackRoadPlan P;
        // Intersect consecutive offset lines. Width changes taper across a
        // segment using the narrower adjacent width at each shared vertex.
        for(int32 I=0;I<Count;++I)
        {
            const int32 Prev=(I+Count-1)%Count,Next=(I+1)%Count;
            const FVector A=(N[I]-N[Prev]).GetSafeNormal2D(),B=(N[Next]-N[I]).GetSafeNormal2D();
            const FVector R1=FVector::CrossProduct(FVector::UpVector,A),R2=FVector::CrossProduct(FVector::UpVector,B);
            const FVector M=(R1+R2).GetSafeNormal2D();
            const double Dot=FVector::DotProduct(M,R2);
            if(Dot<.5)return false; // no extreme mitres or reversal
            const double Width=FMath::Min(W[Prev],W[I]);
            const FVector Center=N[I]-FVector(0,0,120),Offset=M*(Width/Dot);
            P.LeftEdge.Add(Center-Offset);P.RightEdge.Add(Center+Offset);
        }
        // Reject intersecting non-adjacent boundary segments and crossed sides.
        for(int32 I=0;I<Count;++I)
        {
            const int32 J=(I+1)%Count;
            if(FVector::Dist2D(P.LeftEdge[I],P.LeftEdge[J])<100||
                FVector::Dist2D(P.RightEdge[I],P.RightEdge[J])<100)return false;
            for(int32 K=0;K<Count;++K)
            {
                const int32 L=(K+1)%Count;
                if(EdgesIntersect(P.LeftEdge[I],P.LeftEdge[J],P.RightEdge[K],P.RightEdge[L]))return false;
                if(I<K&&J!=K&&L!=I&&
                    (EdgesIntersect(P.LeftEdge[I],P.LeftEdge[J],P.LeftEdge[K],P.LeftEdge[L])||
                     EdgesIntersect(P.RightEdge[I],P.RightEdge[J],P.RightEdge[K],P.RightEdge[L])))return false;
            }
            const FVector A=P.LeftEdge[I],B=P.RightEdge[I],C=P.LeftEdge[J],D=P.RightEdge[J];
            if(CrossXY(B-A,C-A)>=-1||CrossXY(D-B,C-B)>=-1)return false;
            const int32 Base=P.Vertices.Num();
            P.Vertices.Append({A,B,C,D});
            // UE clockwise front-face winding; both triangles share the seam.
            P.Triangles.Append({Base,Base+1,Base+2,Base+1,Base+3,Base+2});
        }
        Out=MoveTemp(P);return true;
    }
}
