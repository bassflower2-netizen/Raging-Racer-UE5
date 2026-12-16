#pragma once
#include "DefinedTrackObstacles.h"
namespace RagingRacer
{
    // Conservative planar hull clearance against the authored obstacle boxes.
    // Vertical clearance is intentionally ignored: the AI does not assume a jump.
    inline bool ClearsDefinedRouteObstacles(const TArray<FDefinedTrackObstacle>& Obstacles,
        const FVector& P,double Clearance=130)
    {
        if(P.ContainsNaN()||!FMath::IsFinite(Clearance)||Clearance<0)return false;
        for(const auto& O:Obstacles)
        {
            // Invalid authored obstacle geometry must not be interpreted as free road.
            if(O.Center.ContainsNaN()||O.Forward.ContainsNaN()||O.Size.ContainsNaN()||
                O.Size.X<=0.||O.Size.Y<=0.)return false;
            const double PlanarLength=FVector::Dist2D(O.Forward,FVector(0,0,0));
            if(!FMath::IsFinite(PlanarLength)||PlanarLength<.001)return false;
            const FVector Forward(O.Forward.X/PlanarLength,O.Forward.Y/PlanarLength,0.);
            const FVector Side=FVector::CrossProduct(FVector::UpVector,Forward);
            const FVector Delta=P-O.Center;
            if(FMath::Abs(FVector::DotProduct(Delta,Forward))<=O.Size.X*.5+Clearance &&
                FMath::Abs(FVector::DotProduct(Delta,Side))<=O.Size.Y*.5+Clearance)return false;
        }
        return true;
    }
    inline bool DefinedRouteChord(const FTrackRoadPlan& Road,const TArray<FDefinedTrackObstacle>& Obstacles,
        const FVector& A,const FVector& B,bool bRecovering)
    {
        if(A.ContainsNaN()||B.ContainsNaN())return false;
        const double Distance=FVector::Dist2D(A,B);
        // Do not silently coarsen the clearance sampling for oversized chords.
        // Normal lookahead is below 800 cm; reject unsupported long queries.
        if(!FMath::IsFinite(Distance)||Distance>3200.)return false;
        const int32 Steps=FMath::Clamp(FMath::CeilToInt(Distance/50),1,64);
        const bool StartClear=IsInsideRoad(Road,A,150);
        for(int32 I=0;I<=Steps;++I)
        {
            const double T=double(I)/Steps;
            const FVector P=FMath::Lerp(A,B,T);
            // Permit an inward chord from a wall-adjacent start, but require
            // full clearance at its endpoint. No off-road shortcuts.
            const double Margin=I==0?0:((bRecovering||!StartClear)?150*T:150);
            if(!IsInsideRoad(Road,P,Margin)||!ClearsDefinedRouteObstacles(Obstacles,P))return false;
        }
        return true;
    }
    // Navigate along the physical ring, never grant checkpoint progress.
    // Publish aim and recovery state together only when a clear chord exists.
    inline bool ResolveDefinedRoute(const FTrackDefinition& D,const FTrackRoadPlan& Road,
        int32 Gate,int64 Progress,const FVector& P,double Speed,bool WasRecovering,FVector& Out,bool& Recovering,const TArray<FDefinedTrackObstacle>& Obstacles={})
    {
        const auto& G=D.GetGateDistances();
        if(!G.IsValidIndex(Gate)||Progress<0||!FMath::IsFinite(Speed)||P.ContainsNaN())return false;
        double S=0,Offset=0,SectorS=0,Start=0,End=0;
        if(!D.ProjectNearest(P,S,Offset)||Offset>1200)return false;
        const double Length=D.GetLength();
        const bool ValidSector=D.ProjectExpectedSector(Progress,Gate,P,SectorS,Start,End);
        // Use the same accepted-sector coordinate as race rank and tactical
        // planning. Only an out-of-sector recovery uses nearest overall road.
        if(ValidSector)S=SectorS;
        else End=G[Gate];
        const double Before=End-450.;
        double ToBefore=FMath::Fmod(Before-S,Length);
        if(ToBefore<0.)ToBefore+=Length;
        const double Behind=ValidSector?End-S:0.;
        // Gate sweeps require a strictly negative starting plane distance.
        // A tolerated sector projection on or beyond an unconfirmed gate
        // must therefore reapproach, even without a previous recovery flag.
        bool MissedPlane=false;
        if(ValidSector&&Behind<=1.)
        {
            FVector GateCenter,GateForward;
            double GateWidth=0.;
            if(!D.Sample(End,GateCenter,GateForward,GateWidth))return false;
            MissedPlane=FVector::DotProduct(P-GateCenter,GateForward)>=0.;
        }
        bool CandidateRecovery=!ValidSector||MissedPlane||(WasRecovering&&Behind<400.);
        double Direction=1,Distance=FMath::Clamp(Speed*.55,450.0,750.0);
        if(CandidateRecovery)
        {
            Direction=ToBefore<=Length*.5?1:-1;
            Distance=FMath::Min(450.0,Direction>0?ToBefore:Length-ToBefore);
            if(Distance<50){Direction=1;Distance=450;CandidateRecovery=false;}
        }
        else Distance=FMath::Min(Distance,Behind+300);
        // Try progressively shorter chords so a bend cannot cut across the inner wall.
        for(int32 I=0;I<5;++I)
        {
            FVector Target,F;double W;
            if(!D.Sample(S+Direction*Distance,Target,F,W))return false;
            if(DefinedRouteChord(Road,Obstacles,P,Target,CandidateRecovery)){Out=Target;Recovering=CandidateRecovery;return true;}
            // If a roadside obstruction blocks the direct approach, test
            // short side-offset goals without abandoning the expected gate.
            const FVector Side=FVector::CrossProduct(FVector::UpVector,F);
            // Prefer the nearer clear lateral goal rather than always turning
            // left first. This reduces unnecessary cross-lane movement.
            const FVector Left=Target-Side*250.;
            const FVector Right=Target+Side*250.;
            const bool PreferLeft=FVector::Dist2D(P,Left)<=FVector::Dist2D(P,Right);
            // Try a smaller lateral displacement when the preferred full
            // lane offset is blocked, before shortening forward lookahead.
            for(double Shift:{PreferLeft?-250.0:250.0,PreferLeft?-125.0:125.0,
                PreferLeft?250.0:-250.0,PreferLeft?125.0:-125.0})
            {
                const FVector Alternate=Target+Side*Shift;
                if(DefinedRouteChord(Road,Obstacles,P,Alternate,CandidateRecovery))
                {Out=Alternate;Recovering=CandidateRecovery;return true;}
            }
            Distance*=.5;
        }
        return false;
    }
}
