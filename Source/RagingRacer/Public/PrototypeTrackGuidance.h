#pragma once
#include "DefinedStartGrid.h"
#include "RaceDirectorState.h"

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
    // Read-only guidance from the accepted player checkpoint sequence.
    // Do not infer the next gate from proximity or rival progress.
    inline int32 ReadHighlightedGate(const FRaceDirectorState& Race,const FGuid& Player,int32 VisualGateCount)
    {
        if((Race.GetPhase()!=ERacePhase::Running&&Race.GetPhase()!=ERacePhase::Countdown)||
            VisualGateCount<2||VisualGateCount>64||Race.GetGateCount()!=VisualGateCount)return INDEX_NONE;
        const auto* P=Race.Find(Player);
        if(!P||P->Checkpoints.IsFinished())return INDEX_NONE;
        const int32 Gate=P->Checkpoints.GetNextGate();
        return Gate>=0&&Gate<VisualGateCount?Gate:INDEX_NONE;
    }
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
    // Distance along the expected centreline sector, not a shortcut across
    // corners. If the driver missed a gate or left the sector, fail closed.
    inline bool ReadCheckpointRouteDistance(const FTrackDefinition& Track,
        const FTrackRoadPlan& Road,const FRaceCheckpointState& Progress,
        const FVector& Position,double& OutCm)
    {
        const auto& Gates=Track.GetGateDistances();
        const int32 Next=Progress.GetNextGate();
        const double Length=Track.GetLength();
        if(Progress.IsFinished()||Gates.Num()<2||!Gates.IsValidIndex(Next)||
            !FMath::IsFinite(Length)||Length<=0||Position.ContainsNaN()||
            !IsInsideRoad(Road,Position,0.))return false;
        const double Start=Progress.GetProgress()==0?0.:Gates[(Next+Gates.Num()-1)%Gates.Num()];
        double End=Gates[Next];
        if(End<=Start)End+=Length;
        double S=0,Offset=0,W=0;
        FVector P,F;
        if(!Track.ProjectNearest(Position,S,Offset)||!Track.Sample(S,P,F,W)||Offset>W)return false;
        if(End>Length&&S<Start)S+=Length;
        if(S<Start-1.||S>End+1.)return false;
        OutCm=FMath::Clamp(End-S,0.,End-Start);
        return true;
    }
    // Draw the remaining expected sector using every actual centreline vertex.
    // No chords across corners; no line when the sector projection is invalid.
    inline bool BuildCheckpointRouteLine(const FTrackDefinition& Track,
        const FTrackRoadPlan& Road,const FRaceCheckpointState& Progress,
        const FVector& Position,TArray<FVector>& Out)
    {
        double Remaining=0;
        if(!ReadCheckpointRouteDistance(Track,Road,Progress,Position,Remaining)||Remaining<=1.)return false;
        const auto& Gates=Track.GetGateDistances();
        const auto& Nodes=Track.GetNodes();
        const double Length=Track.GetLength();
        const int32 Next=Progress.GetNextGate();
        const double End=Next==0&&Progress.GetProgress()>0?Length+Gates[0]:Gates[Next];
        const double Begin=End-Remaining;
        FVector P,F;double W=0;
        TArray<FVector> Line;
        if(!Track.Sample(Begin,P,F,W))return false;
        Line.Add(P);
        for(int32 Lap=0;Lap<=1;++Lap)
        {
            double S=Lap*Length;
            for(int32 I=0;I<Nodes.Num();++I)
            {
                if(S>Begin+.001&&S<End-.001)Line.Add(Nodes[I]);
                S+=FVector::Dist2D(Nodes[I],Nodes[(I+1)%Nodes.Num()]);
            }
        }
        if(!Track.Sample(End,P,F,W))return false;
        Line.Add(P);
        if(Line.Num()<2||Line.Num()>Nodes.Num()+2)return false;
        Out=MoveTemp(Line);return true;
    }
    enum class ECornerCueKind:uint8 { None, Left, Right, SharpLeft, SharpRight };
    struct FTrackCornerCue
    {
        ECornerCueKind Kind=ECornerCueKind::None;
        double DistanceCm=0;
    };
    // Read the next meaningful centreline bend within a speed-dependent
    // horizon. UE's +Y is right when facing +X. No steering/braking advice
    // or guarantee about the fastest line through obstacles.
    inline FTrackCornerCue ReadTrackCornerCue(const FTrackDefinition& Track,
        const FTrackRoadPlan& Road,const FVector& Position,const FVector& Velocity)
    {
        const auto& Nodes=Track.GetNodes();
        const int32 Count=Nodes.Num();
        const double Length=Track.GetLength(),Speed=Velocity.Size2D();
        if(Count<3||Length<=0||!FMath::IsFinite(Length)||Position.ContainsNaN()||
            Velocity.ContainsNaN()||!FMath::IsFinite(Speed)||Speed<250.||
            !IsInsideRoad(Road,Position,0.))return {};
        double S=0,Offset=0,W=0;
        FVector P,F;
        if(!Track.ProjectNearest(Position,S,Offset)||!Track.Sample(S,P,F,W)||Offset>W||
            FVector::DotProduct(F,Velocity.GetSafeNormal2D())<.35)return {};
        const double Horizon=FMath::Min(Length*.5,FMath::Clamp(Speed*2.0,1000.,6500.));
        double At=0,Best=Horizon+1.;
        FTrackCornerCue Cue;
        for(int32 I=0;I<Count;++I)
        {
            double Ahead=At-S;
            if(Ahead<0)Ahead+=Length;
            if(Ahead>=100.&&Ahead<=Horizon&&Ahead<Best)
            {
                const FVector In=(Nodes[I]-Nodes[(I+Count-1)%Count]).GetSafeNormal2D();
                const FVector Out=(Nodes[(I+1)%Count]-Nodes[I]).GetSafeNormal2D();
                const double Dot=FVector::DotProduct(In,Out);
                const double Turn=FVector::CrossProduct(In,Out).Z;
                // At least 30 degrees; sharp at 75 degrees or more.
                if(Dot<=.8660254037844386&&FMath::Abs(Turn)>.01)
                {
                    const bool Sharp=Dot<=.2588190451025207;
                    Cue={Turn>0?(Sharp?ECornerCueKind::SharpRight:ECornerCueKind::Right):
                        (Sharp?ECornerCueKind::SharpLeft:ECornerCueKind::Left),Ahead};
                    Best=Ahead;
                }
            }
            At+=FVector::Dist2D(Nodes[I],Nodes[(I+1)%Count]);
        }
        return Cue;
    }
    struct FCheckpointRecoveryHint
    {
        FVector Approach=FVector::ZeroVector;
        int32 Gate=INDEX_NONE;
    };
    // Only offer recovery when on-road projection is valid but outside the
    // expected sector. The target is on the approach side, not beyond the
    // directed gate. This is guidance, never automatic steering or teleport.
    inline bool ReadCheckpointRecovery(const FTrackDefinition& Track,
        const FTrackRoadPlan& Road,const FRaceCheckpointState& Progress,
        const FVector& Position,FCheckpointRecoveryHint& Out)
    {
        const auto& Gates=Track.GetGateDistances();
        const int32 Next=Progress.GetNextGate();
        const double Length=Track.GetLength();
        if(Progress.IsFinished()||Gates.Num()<2||!Gates.IsValidIndex(Next)||
            !FMath::IsFinite(Length)||Length<=0||Position.ContainsNaN()||
            !IsInsideRoad(Road,Position,0.))return false;
        double S=0,Offset=0,W=0;
        FVector P,F;
        if(!Track.ProjectNearest(Position,S,Offset)||!Track.Sample(S,P,F,W)||Offset>W)return false;
        const double Start=Progress.GetProgress()==0?0.:Gates[(Next+Gates.Num()-1)%Gates.Num()];
        double End=Gates[Next];
        if(End<=Start)End+=Length;
        if(End>Length&&S<Start)S+=Length;
        // A small grace band avoids transient warnings at the gate plane.
        if(S>=Start-100.&&S<=End+100.)return false;
        // Select a point on the preceding centreline sector, keeping away
        // from the plane even when the approach contains a bend.
        const double Back=FMath::Min(300.,(End-Start)*.5);
        if(Back<50.||!Track.Sample(End-Back,P,F,W)||!IsInsideRoad(Road,P,50.))return false;
        const auto Actual=Track.Gates();
        if(!Actual.IsValidIndex(Next)||
            FVector::DotProduct(P-Actual[Next].Center,Actual[Next].Forward)>=-25.)return false;
        Out={P,Next};return true;
    }
    enum class ETrackTravelDirection:uint8 { Unknown, Forward, Reverse };
    // Classify actual velocity, not chassis yaw. Suppress ambiguous sharp
    // corners, stationary motion and off-road projections.
    inline ETrackTravelDirection ReadTrackTravelDirection(const FTrackDefinition& Track,
        const FTrackRoadPlan& Road,const FVector& Position,const FVector& Velocity)
    {
        if(Position.ContainsNaN()||Velocity.ContainsNaN()||Velocity.Size2D()<250.||
            !IsInsideRoad(Road,Position,0.))return ETrackTravelDirection::Unknown;
        double S=0,Offset=0,W=0;
        FVector P,F,Before,After;
        if(!Track.ProjectNearest(Position,S,Offset)||!Track.Sample(S-180.,P,Before,W)||
            !Track.Sample(S+180.,P,After,W)||!Track.Sample(S,P,F,W)||Offset>W||
            FVector::DotProduct(Before,After)<.8)return ETrackTravelDirection::Unknown;
        const double Alignment=FVector::DotProduct(Velocity.GetSafeNormal2D(),F);
        if(Alignment<-.65)return ETrackTravelDirection::Reverse;
        if(Alignment>.35)return ETrackTravelDirection::Forward;
        return ETrackTravelDirection::Unknown;
    }
    class FWrongWayCue
    {
        FGuid RaceKey;
        double LastTime=-1,ReverseSeconds=0;
        bool PreviousReverse=false;
    public:
        bool Sample(const FGuid& Key,double Elapsed,bool Eligible,ETrackTravelDirection Direction)
        {
            if(!Eligible||!Key.IsValid()||!FMath::IsFinite(Elapsed)||Elapsed<0)
            {*this=FWrongWayCue{};return false;}
            if(!(RaceKey==Key)||LastTime<0||Elapsed<LastTime||Elapsed-LastTime>.5)
            {
                RaceKey=Key;LastTime=Elapsed;ReverseSeconds=0;
                PreviousReverse=Direction==ETrackTravelDirection::Reverse;return false;
            }
            const double Dt=Elapsed-LastTime;LastTime=Elapsed;
            if(Direction!=ETrackTravelDirection::Reverse){ReverseSeconds=0;PreviousReverse=false;return false;}
            if(PreviousReverse)ReverseSeconds=FMath::Min(2.,ReverseSeconds+Dt);
            PreviousReverse=true;
            return ReverseSeconds>=1.25;
        }
    };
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
