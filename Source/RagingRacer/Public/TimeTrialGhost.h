#pragma once
#include "RaceMotionBatch.h"

namespace RagingRacer
{
    // One session reference for the last selected time-trial combination.
    // It never spawns a pawn, contributes a gate crossing or writes a save.
    struct FTrialKey
    {
        int32 World=0,Vehicle=0,Driver=0,Layout=0;
        bool Valid()const
        {
            return World>=0&&World<12&&Vehicle>=0&&Vehicle<12&&
                Driver>=0&&Driver<12&&Layout>0;
        }
        bool Matches(const FTrialKey& Other)const
        {
            return World==Other.World&&Vehicle==Other.Vehicle&&Driver==Other.Driver&&Layout==Other.Layout;
        }
    };
    struct FTrialSample
    {
        double Time=0.;
        FVector Position=FVector::ZeroVector;
        bool Visible=false;
    };
    class FTrialLap
    {
        TArray<FTrialSample> Path;
        double Period=.05;
    public:
        static constexpr int32 Capacity=8192;
        TArray<double> Splits;
        int32 Count()const{return Path.Num();}
        double Duration()const{return Count()>1?Path.Last().Time:0.;}
        void Add(double Time,const FVector& Position,bool Visible,bool Boundary)
        {
            if(!FMath::IsFinite(Time)||Time<0.||(Visible&&Position.ContainsNaN()))return;
            if(!Path.IsEmpty())
            {
                const double Delta=Time-Path.Last().Time;
                if(Delta<=0.||(!Boundary&&Delta+1.e-8<Period&&Visible==Path.Last().Visible))return;
            }
            if(Count()==Capacity)
            {
                TArray<FTrialSample> Reduced;
                Reduced.Reserve(Capacity);
                for(int32 I=0;I<Count();I+=2)Reduced.Add(Path[I]);
                Path=MoveTemp(Reduced);
                Period*=2.;
            }
            Path.Add({Time,Visible?Position:FVector::ZeroVector,Visible});
        }
        bool Sample(double Time,FVector& Out)const
        {
            if(!FMath::IsFinite(Time)||Count()<2||Time<Path[0].Time||Time>Duration())return false;
            int32 A=0,B=Count();
            while(B-A>1)
            {
                const int32 Mid=(A+B)/2;
                if(Path[Mid].Time<=Time)A=Mid;
                else B=Mid;
            }
            if(!Path[A].Visible)return false;
            Out=Path[A].Position;
            if(B==Count()||Time==Path[A].Time||!Path[B].Visible)return true;
            const double Gap=Path[B].Time-Path[A].Time;
            if(Gap>.41||FVector::Dist2D(Out,Path[B].Position)>Gap*8000.)return false;
            Out=Out+(Path[B].Position-Out)*((Time-Path[A].Time)/Gap);
            return !Out.ContainsNaN();
        }
    };
    class FTimeTrialGhost
    {
        FTrialKey Key;
        FTrialLap Current,Best;
        int64 Progress=0;
        double Started=-1.,PreviousBest=0.,LastDelta=0.;
        bool Compared=false;
        int32 NewBestLap=0;
    public:
        void Begin(const FTrialKey& Choice)
        {
            if(!Choice.Valid()||!Key.Matches(Choice))Best=FTrialLap{};
            Key=Choice;
            Current=FTrialLap{};
            PreviousBest=Best.Duration();
            Started=-1.;Progress=0;NewBestLap=0;Compared=false;LastDelta=0.;
        }
        double ReferenceTime()const{return Best.Duration();}
        double BestAtStart()const{return PreviousBest;}
        int32 ImprovedOnLap()const{return NewBestLap;}
        bool GetLastDelta(double& Out)const
        {
            if(!Compared)return false;
            Out=LastDelta;
            return true;
        }
        bool Project(double Elapsed,FVector& Out)const
        {
            return Started>=0.&&Best.Sample(Elapsed-Started,Out);
        }

        // Called after the director settles each motion segment. A sweep on
        // its own cannot start a lap. Only an accepted start/finish crossing
        // can publish a complete reference or reset the lap clock.
        void Observe(const FRaceDirectorState& Race,const FRacerMotion& Motion,const FRaceGateGeometry& Line)
        {
            const bool Finished=Race.GetPhase()==ERacePhase::Finished;
            if(!Key.Valid()||(!Finished&&Race.GetPhase()!=ERacePhase::Running))return;
            const auto* P=Race.Find(Motion.Racer);
            if(!P||P->LapStartedAt<0.||P->Checkpoints.GetProgress()<Progress)return;
            const bool Visible=Motion.bContinuous&&Motion.bEligible;
            const int64 NewProgress=P->Checkpoints.GetProgress();
            if(NewProgress>Progress)
            {
                const bool Crossed=P->LapStartedAt!=Started;
                const int32 Index=Crossed?Race.GetGateCount()-1:P->Splits.LastGate-1;
                Compared=Started>=0.&&Best.Splits.IsValidIndex(Index)&&P->Splits.LastTime>=0.;
                if(Compared)LastDelta=P->Splits.LastTime-Best.Splits[Index];
                if(Crossed)
                {
                    double Alpha=0.;
                    if(!Line.Sweep(Motion.Previous,Motion.Current,Visible,Alpha))return;
                    const FVector Point=FMath::Lerp(Motion.Previous,Motion.Current,Alpha);
                    if(Started>=0.)
                    {
                        const double Time=P->LapStartedAt-Started;
                        Current.Add(Time,Point,true,true);
                        if(Time>0.&&Time==Current.Duration()&&Current.Splits.Num()==Race.GetGateCount()-1&&
                            (Best.Duration()<=0.||Time<Best.Duration()))
                        {
                            Current.Splits.Add(Time);
                            Best=MoveTemp(Current);
                            NewBestLap=P->Checkpoints.GetCompletedLaps();
                        }
                    }
                    Current=FTrialLap{};
                    Started=Finished?-1.:P->LapStartedAt;
                    if(!Finished)Current.Add(0.,Point,true,true);
                }
                else if(Index==Current.Splits.Num()&&P->Splits.LastTime>=0.)
                    Current.Splits.Add(P->Splits.LastTime);
                Progress=NewProgress;
            }
            if(!Finished&&Started>=0.)
                Current.Add(Race.GetElapsed()-Started,Motion.Current,Visible,false);
        }
    };
}
