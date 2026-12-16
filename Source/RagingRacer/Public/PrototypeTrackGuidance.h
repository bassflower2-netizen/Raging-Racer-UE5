#pragma once
#include "DefinedStartGrid.h"

namespace RagingRacer
{
    enum class ETrackGuideKind:uint8 { Edge, Corner, Grid };
    struct FTrackGuideMark
    {
        ETrackGuideKind Kind;
        FVector Center,Forward,Size;
    };
    inline constexpr int32 TrackGuideLimit=160;
    struct FGateAccent
    {
        int32 GateIndex=INDEX_NONE;
        FVector Center,Forward,Size;
    };
    inline constexpr int32 GateAccentLimit=256;
    // Low-profile contrasting brackets around the actual gate plane.
    // Every corner must fit the physical road; never add collision or move a gate.
    inline bool BuildGateAccents(const FTrackDefinition& Track,const FTrackRoadPlan& Road,TArray<FGateAccent>& Out)
    {
        const auto Gates=Track.Gates();
        if(Gates.Num()<2||Gates.Num()>64||Road.LeftEdge.Num()!=Track.GetNodes().Num()||
            Road.RightEdge.Num()!=Track.GetNodes().Num())return false;
        TArray<FGateAccent> Marks;
        for(int32 I=0;I<Gates.Num();++I)
        {
            const auto& G=Gates[I];
            if(!G.IsValid())return false;
            const FVector Side=FVector::CrossProduct(FVector::UpVector,G.Forward);
            const double Width=FMath::Min(85.,G.HalfWidth*.20);
            for(double Lateral:{-1.,1.})
                for(double Along:{-1.,1.})
                {
                    const FVector Center=G.Center+Side*(Lateral*G.HalfWidth*.72)+G.Forward*(Along*100.)-FVector(0,0,112);
                    bool Fits=true;
                    for(double X:{-1.,1.})for(double Y:{-1.,1.})
                        Fits &= IsInsideRoad(Road,Center+G.Forward*(X*25.)+Side*(Y*Width*.5),30.);
                    if(Fits)Marks.Add({I,Center,G.Forward,FVector(50.,Width,2.)});
                }
        }
        if(Marks.Num()>GateAccentLimit)return false;
        Out=MoveTemp(Marks);return true;
    }
    // Cosmetic markers only. Wall markers follow the existing wall centreline;
    // grid strips are checked against the actual road polygon.
    inline bool BuildPrototypeTrackGuidance(const FTrackDefinition& Track,
        const FTrackRoadPlan& Road,TArray<FTrackGuideMark>& Out)
    {
        const int32 Count=Road.LeftEdge.Num();
        if(Count<3||Count>24||Road.RightEdge.Num()!=Count||Track.GetNodes().Num()!=Count)return false;
        TArray<FTrackGuideMark> Marks;
        for(const auto* Edge:{&Road.LeftEdge,&Road.RightEdge})
            for(int32 I=0;I<Count;++I)
            {
                const FVector A=(*Edge)[I],B=(*Edge)[(I+1)%Count];
                const FVector Delta=B-A;
                const double Length=Delta.Size2D();
                if(!FMath::IsFinite(Length)||Length<100)return false;
                const FVector F=Delta.GetSafeNormal2D();
                const double SizeX=FMath::Min(130.,Length*.12);
                // One regular reflector and a pair of contrasting approach markers.
                for(int32 K=0;K<3;++K)
                {
                    const double T=K==0?.42:K==1?.72:.90;
                    Marks.Add({K==0?ETrackGuideKind::Edge:ETrackGuideKind::Corner,
                        A+Delta*T+FVector(0,0,605),F,{SizeX,78,10}});
                }
            }
        TArray<FVector> Grid;
        if(!BuildDefinedStartGrid(Track,Road,Grid))return false;
        const auto Gates=Track.Gates();
        const FVector F=Gates[0].Forward,R=FVector::CrossProduct(FVector::UpVector,F);
        for(const auto& P:Grid)
            for(double Side:{-1.,1.})
            {
                const FVector Center=P+R*(Side*122.)-FVector(0,0,113);
                bool Fits=true;
                for(double Along:{-1.,1.})
                    for(double Across:{-1.,1.})
                        Fits &= IsInsideRoad(Road,Center+F*(Along*85.)+R*(Across*6.),50.);
                if(Fits)Marks.Add({ETrackGuideKind::Grid,Center,F,{170,12,2}});
            }
        if(Marks.Num()>TrackGuideLimit)return false;
        Out=MoveTemp(Marks);return true;
    }
}
