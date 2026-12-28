#pragma once
#include "RaceDirectorState.h"

namespace RagingRacer
{
    enum class EMapCarState : uint8 { Racing, Offline, Hidden, Finished };
    struct FMapReplayCar
    {
        FVector Position=FVector::ZeroVector;
        int32 Rank=0,Lap=0;
        EMapCarState State=EMapCarState::Racing;
    };
    struct FMapReplayFrame
    {
        double Time=0.;
        FMapReplayCar Cars[4];

        // Keep stable grid identities even as the leaderboard changes.
        bool ReadCar(int32 Slot,const FRaceDirectorState& Race,const FGuid& Id,
            const FVector& Position,bool Active,bool Visible)
        {
            if(Slot<0||Slot>=4||Position.ContainsNaN())return false;
            const auto* Progress=Race.Find(Id);
            if(!Progress)return false;
            auto& Car=Cars[Slot];
            Car.Rank=Race.GetRank(Id);
            Car.Lap=Progress->Checkpoints.GetCompletedLaps();
            if(Progress->Checkpoints.IsFinished())Car.State=EMapCarState::Finished;
            else
            {
                ++Car.Lap;
                Car.State=!Active?EMapCarState::Offline:!Visible?EMapCarState::Hidden:EMapCarState::Racing;
            }
            Car.Position=Car.State==EMapCarState::Racing?Position:FVector::ZeroVector;
            return true;
        }
    };

    enum class EMapMoment : uint8 { Start, Gain, Loss, Outage, Lap, Finish };
    struct FMapMoment
    {
        double Time=0.;
        EMapMoment Kind=EMapMoment::Start;
        int32 Rank=0,Lap=0;
    };

    // Local map history, independent of simulation, save data and scoring.
    // Thin older samples uniformly for unusually long races. Always retain
    // the grid and the final classification, even between sample ticks.
    class FRaceMapReplay
    {
        TArray<FMapReplayFrame> Frames;
        double Period=.1;
        bool Sealed=false;
        TArray<FMapMoment> Moments;

        void BuildMoments()
        {
            // Reserve independent marks for both lap transitions and the
            // finish. Within each time bucket prefer an outage over a pass.
            // Avoid collecting a marker for every frame of a position duel.
            constexpr int32 Buckets=48;
            int32 Bucket=INDEX_NONE;
            const auto& Start=Frames[0].Cars[0];
            Moments.Add({0.,EMapMoment::Start,Start.Rank,Start.Lap});
            int32 StableRank=Start.Rank,Since=0;
            for(int32 I=1;I<Count()-1;++I)
            {
                const auto& Car=Frames[I].Cars[0];
                const auto& Prev=Frames[I-1].Cars[0];
                if(Car.Rank!=Prev.Rank)Since=I;
                const double Now=Frames[I].Time;
                const bool Change=Car.Rank!=StableRank&&Now-Frames[Since].Time>=.5;
                const bool Outage=Car.State==EMapCarState::Offline&&Prev.State!=EMapCarState::Offline;
                if(Car.Lap!=Prev.Lap)
                    Moments.Add({Now,EMapMoment::Lap,Car.Rank,Car.Lap});
                else if(Outage||Change)
                {
                    const auto Kind=Outage?EMapMoment::Outage:Car.Rank<StableRank?EMapMoment::Gain:EMapMoment::Loss;
                    const FMapMoment Mark{Now,Kind,Car.Rank,Car.Lap};
                    const int32 Index=FMath::Clamp(FMath::FloorToInt(Now/Duration()*Buckets),0,Buckets-1);
                    if(Index!=Bucket)Moments.Add(Mark);
                    else if(Outage&&(Moments.Last().Kind==EMapMoment::Gain||Moments.Last().Kind==EMapMoment::Loss))
                        Moments[Moments.Num()-1]=Mark;
                    Bucket=Index;
                }
                if(Change)StableRank=Car.Rank;
            }
            const auto& End=Frames.Last().Cars[0];
            Moments.Add({Duration(),EMapMoment::Finish,End.Rank,End.Lap});
        }
    public:
        static constexpr int32 Capacity=8192;
        int32 Count()const{return Frames.Num();}
        bool Ready()const{return Sealed&&Count()>=2;}
        double Duration()const{return Ready()?Frames.Last().Time:0.;}
        const TArray<FMapMoment>& GetMoments()const{return Moments;}
        const FMapMoment* AtOrBefore(double Time)const
        {
            if(!Ready()||!FMath::IsFinite(Time)||Time<0.||Time>Duration())return nullptr;
            for(int32 I=Moments.Num()-1;I>=0;--I)if(Moments[I].Time<=Time)return &Moments[I];
            return nullptr;
        }
        double Jump(double Time,bool Next)const
        {
            if(!Ready()||!FMath::IsFinite(Time))return 0.;
            if(Next)
            {
                for(const auto& M:Moments)if(M.Time>Time)return M.Time;
                return Duration();
            }
            for(int32 I=Moments.Num()-1;I>=0;--I)if(Moments[I].Time<Time)return Moments[I].Time;
            return 0.;
        }
        void Reset(){*this=FRaceMapReplay{};}
        bool Due(double Time,bool Final)const
        {
            if(Sealed||!FMath::IsFinite(Time)||Time<0.)return false;
            if(Frames.IsEmpty())return Time==0.&&!Final;
            return Time>Frames.Last().Time&&(Final||Time-Frames.Last().Time+1.e-8>=Period);
        }
        bool Record(const FMapReplayFrame& Frame,bool Final)
        {
            if(!Due(Frame.Time,Final)||(Frame.Cars[0].State==EMapCarState::Finished)!=Final)return false;
            bool Seen[4]={};
            for(const auto& Car:Frame.Cars)
            {
                if(Car.Position.ContainsNaN()||Car.Lap<1||Car.Lap>3||
                    Car.Rank<1||Car.Rank>4||Seen[Car.Rank-1])return false;
                Seen[Car.Rank-1]=true;
            }
            if(Count()==Capacity)
            {
                TArray<FMapReplayFrame> Reduced;
                Reduced.Reserve(Capacity);
                for(int32 I=0;I<Count();I+=2)Reduced.Add(Frames[I]);
                Frames=MoveTemp(Reduced);
                Period*=2.;
            }
            Frames.Add(Frame);
            Sealed=Final;
            if(Sealed)BuildMoments();
            return true;
        }
        bool Sample(double Time,FMapReplayFrame& Out)const
        {
            if(!Ready()||!FMath::IsFinite(Time)||Time<0.||Time>Duration())return false;
            int32 Low=0,High=Count();
            while(High-Low>1)
            {
                const int32 Middle=(Low+High)/2;
                if(Frames[Middle].Time<=Time)Low=Middle;
                else High=Middle;
            }
            Out=Frames[Low];
            if(High==Count())return true;
            const auto& Next=Frames[High];
            const double Gap=Next.Time-Out.Time;
            const double Alpha=(Time-Out.Time)/Gap;
            Out.Time=Time;
            // Do not anticipate a pass, disappearance, respawn or finish.
            // Avoid drawing a chord across a bend after heavy thinning.
            if(Gap<=.42)
                for(int32 I=0;I<4;++I)
                {
                    auto& Car=Out.Cars[I];
                    const auto& To=Next.Cars[I];
                    if(Car.State==EMapCarState::Racing&&To.State==EMapCarState::Racing&&
                        FVector::Dist2D(Car.Position,To.Position)<=6000.*Gap)
                        Car.Position=Car.Position+(To.Position-Car.Position)*Alpha;
                }
            return true;
        }
    };

    struct FMapReplayKeys
    {
        bool Toggle=false,Pause=false,Back=false,Forward=false,Slower=false,Faster=false;
        bool PreviousMoment=false,NextMoment=false;
    };
    class FMapReplayPlayback
    {
        FMapReplayKeys Held;
        bool Open=false,Paused=false;
        double Cursor=0.,Rate=4.;
    public:
        bool IsOpen()const{return Open;}
        bool IsPaused()const{return Paused;}
        double Time()const{return Cursor;}
        double Speed()const{return Rate;}
        void Poll(const FMapReplayKeys& Keys,double Duration,double Seconds,const FRaceMapReplay* Tape=nullptr)
        {
            const auto Last=Held;
            Held=Keys;
            if(!FMath::IsFinite(Duration)||Duration<=0.)
            {Open=Paused=false;Cursor=0.;Rate=4.;return;}
            if(Keys.Toggle&&!Last.Toggle)
            {
                Open=!Open;
                Paused=false;
                Cursor=0.;
                Rate=4.;
                return;
            }
            if(!Open)return;
            if(Keys.Pause&&!Last.Pause)
            {
                if(Cursor>=Duration){Cursor=0.;Paused=false;}
                else Paused=!Paused;
                return;
            }
            if(Tape&&Tape->Ready()&&Tape->Duration()==Duration&&Keys.PreviousMoment!=Keys.NextMoment&&
                ((Keys.PreviousMoment&&!Last.PreviousMoment)||(Keys.NextMoment&&!Last.NextMoment)))
            {
                Cursor=Tape->Jump(Cursor,Keys.NextMoment);
                Paused=true;
                return;
            }
            if(Keys.Slower!=Keys.Faster)
            {
                if(Keys.Slower&&!Last.Slower)Rate=FMath::Max(.5,Rate*.5);
                if(Keys.Faster&&!Last.Faster)Rate=FMath::Min(16.,Rate*2.);
            }
            if(Keys.Back!=Keys.Forward&&((Keys.Back&&!Last.Back)||(Keys.Forward&&!Last.Forward)))
            {
                Cursor=FMath::Clamp(Cursor+(Keys.Back?-5.:5.),0.,Duration);
                Paused=true;
                return;
            }
            if(!Paused&&FMath::IsFinite(Seconds)&&Seconds>0.)
            {
                Cursor=FMath::Min(Duration,Cursor+Seconds*Rate);
                if(Cursor>=Duration)Paused=true;
            }
        }
    };
}
