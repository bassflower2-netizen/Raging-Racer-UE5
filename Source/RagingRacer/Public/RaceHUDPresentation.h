#pragma once
#include "GreyboxHUDLayout.h"
#include "CombatHUDReadout.h"
#include "RaceDirectorState.h"
namespace RagingRacer
{
    struct FRaceHUDRect
    {
        double X,Y,W,H;
        bool Fits(double Width,double Height)const
        {return X>=0&&Y>=0&&W>0&&H>0&&X+W<=Width&&Y+H<=Height;}
        bool Overlaps(const FRaceHUDRect& B)const
        {return X<B.X+B.W&&X+W>B.X&&Y<B.Y+B.H&&Y+H>B.Y;}
    };
    struct FRaceHUDPresentation
    {
        FRaceHUDRect Race,Map,Checkpoint,Conditions,Timing,Standings,Credits,Banner,Actions[4];
        static FRaceHUDPresentation Build(const FGreyboxHUDLayout& L)
        {
            const double W=L.Width,H=L.Height,Card=(W-60)/4;
            FRaceHUDPresentation R{{12,12,320,186},{W-260,92,248,238},{W-260,12,248,68},
                {12,334,320,212},{12,210,320,112},{W-260,450,248,148},
                {W-260,342,248,96},{W*.5-250,12,500,58},{}};
            for(int32 I=0;I<4;++I)R.Actions[I]={12+I*(Card+12),H-108,Card,88};
            return R;
        }
    };
    struct FRaceResultLayout
    {
        FRaceHUDRect Frame,Details,Standings;
        static FRaceResultLayout Build(const FGreyboxHUDLayout& L)
        {
            const double X=L.Width*.5-480.,Y=L.Height*.5-275.;
            return {{X,Y,960,550},{X+20,Y+16,660,518},{X+700,Y+16,240,518}};
        }
    };
    // A lap consists of the ordered sectors from the initial start/finish
    // crossing to its next accepted crossing. This is checkpoint progress,
    // not estimated physical distance within the current sector.
    struct FLapGateProgress
    {
        int32 Completed=0,Total=0;
        bool IsValid() const{return Total>=2&&Completed>=0&&Completed<=Total;}
        double Fraction() const{return IsValid()?double(Completed)/Total:0.;}
    };
    inline FLapGateProgress ReadLapGateProgress(const FRaceDirectorState& Race,const FRacerProgress* P)
    {
        if(!P||(Race.GetPhase()!=ERacePhase::Running&&Race.GetPhase()!=ERacePhase::Countdown&&
            Race.GetPhase()!=ERacePhase::Finished)||Race.GetGateCount()<2)return {};
        const int32 Gates=Race.GetGateCount();
        const int64 Progress=P->Checkpoints.GetProgress();
        if(Progress<0||P->Checkpoints.GetNextGate()<0||P->Checkpoints.GetNextGate()>=Gates)return {};
        const int32 Completed=P->Checkpoints.IsFinished()?Gates:Progress==0?0:static_cast<int32>((Progress-1)%Gates);
        return {Completed,Gates};
    }
    struct FRaceStandingRow
    {
        int32 Slot=0,Rank=0,Lap=0;
        bool Finished=false;
        double FinishTime=-1;
    };
    inline bool ReadWinnerGap(const FRaceStandingRow& Winner,const FRaceStandingRow& Row,double& Gap)
    {
        if(Winner.Rank!=1||Row.Rank<=1||!Winner.Finished||!Row.Finished||
            !FMath::IsFinite(Winner.FinishTime)||!FMath::IsFinite(Row.FinishTime)||
            Winner.FinishTime<0.||Row.FinishTime<Winner.FinishTime)return false;
        Gap=Row.FinishTime-Winner.FinishTime;
        return true;
    }
    inline FString PlayerIntervalLabel(const FRaceDirectorState& Race,const FGuid& Id)
    {
        double Seconds=0.;
        if(!Race.ReadPlayerInterval(Id,Seconds))
        {
            int32 Laps=0;
            return Race.ReadPlayerLapGap(Id,Laps)?FString::Printf(TEXT("%+dL"),Laps):FString(TEXT("--"));
        }
        if(FMath::Abs(Seconds)<.005)return TEXT("0.00");
        if(Seconds>=1000.)return TEXT(">999");
        if(Seconds<=-1000.)return TEXT("<-999");
        return FString::Printf(TEXT("%+.2f"),Seconds);
    }
    inline bool BuildHUDStandings(const FRaceDirectorState& Race,const TArray<FGuid>& Ids,
        int32 LapTarget,TArray<FRaceStandingRow>& Out)
    {
        if(Ids.Num()!=4||LapTarget<=0)return false;
        TArray<FRaceStandingRow> Rows;
        bool Seen[4]={};
        for(int32 I=0;I<Ids.Num();++I)
        {
            const auto* P=Race.Find(Ids[I]);
            const int32 Rank=Race.GetRank(Ids[I]);
            if(!P||Rank<1||Rank>4||Seen[Rank-1])return false;
            Seen[Rank-1]=true;
            const bool Finished=P->Checkpoints.IsFinished()&&P->FinishRank>0;
            const double FinishTime=Finished&&FMath::IsFinite(P->FinishTime)&&P->FinishTime>=0?P->FinishTime:-1.;
            Rows.Add({I,Rank,FMath::Min(LapTarget,P->Checkpoints.GetCompletedLaps()+1),Finished,FinishTime});
        }
        Rows.Sort([](const FRaceStandingRow& A,const FRaceStandingRow& B){return A.Rank<B.Rank;});
        Out=MoveTemp(Rows);return true;
    }
    struct FRacePodiumSlot
    {
        int32 Rank=0,Slot=INDEX_NONE;
        double FinishTime=-1;
        bool Confirmed()const{return Slot>=0&&FinishTime>=0;}
    };
    // Empty podium positions remain empty: race closure is not a finish
    // event for competitors still on the track.
    inline bool BuildConfirmedPodium(const FRaceDirectorState& Race,const TArray<FGuid>& Ids,
        int32 LapTarget,TArray<FRacePodiumSlot>& Out)
    {
        if(Race.GetPhase()!=ERacePhase::Finished)return false;
        TArray<FRaceStandingRow> Rows;
        if(!BuildHUDStandings(Race,Ids,LapTarget,Rows))return false;
        TArray<FRacePodiumSlot> Podium;
        for(int32 Rank:{2,1,3})
        {
            const auto& Row=Rows[Rank-1];
            FRacePodiumSlot Place;
            Place.Rank=Rank;
            if(Row.Finished&&Row.FinishTime>=0)
            {Place.Slot=Row.Slot;Place.FinishTime=Row.FinishTime;}
            Podium.Add(Place);
        }
        Out=MoveTemp(Podium);return true;
    }
    inline const TCHAR* HUDDriverShortName(const FString& Id)
    {
        const TCHAR* Names[]={TEXT("Pippo"),TEXT("Conky"),TEXT("Frank"),TEXT("GameBlamer"),
            TEXT("Dennis"),TEXT("Soren"),TEXT("Viktor"),TEXT("Bram"),TEXT("Rhea"),TEXT("Cole"),TEXT("Nolan"),TEXT("Kira")};
        for(int32 I=0;I<12;++I)if(Id==FString::Printf(TEXT("D%02d"),I+1))return Names[I];
        return TEXT("--");
    }
    enum class ERaceHUDSignal:uint8 { None, Countdown, Go, FinalLap };
    inline ERaceHUDSignal ReadRaceHUDSignal(const FRaceDirectorState& Race,const FRacerProgress* P,int32 LapTarget)
    {
        if(Race.GetPhase()==ERacePhase::Countdown)return ERaceHUDSignal::Countdown;
        if(Race.GetPhase()!=ERacePhase::Running)return ERaceHUDSignal::None;
        const double Elapsed=Race.GetElapsed();
        if(Elapsed>=0&&Elapsed<1.25)return ERaceHUDSignal::Go;
        if(P&&LapTarget>1&&P->Checkpoints.GetCompletedLaps()==LapTarget-1&&
            !P->Checkpoints.IsFinished()&&P->LapStartedAt>=0&&Elapsed>=P->LapStartedAt&&Elapsed-P->LapStartedAt<2.5)
            return ERaceHUDSignal::FinalLap;
        return ERaceHUDSignal::None;
    }
    struct FStartLightPresentation
    {
        int32 Lit=0,Number=0;
        bool Green=false,Visible=false;
        double Accent=0,Progress=0;
    };
    // Read-only cue from the authoritative simulation clock; no independent
    // animation timer, delayed throttle release or additional race state.
    inline FStartLightPresentation ReadStartLights(const FRaceDirectorState& Race)
    {
        FStartLightPresentation R;
        if(Race.GetPhase()==ERacePhase::Countdown)
        {
            const double Remaining=Race.GetCountdown();
            if(!FMath::IsFinite(Remaining)||Remaining<=0)return R;
            R.Visible=true;
            R.Number=Remaining>2?3:Remaining>1?2:1;
            R.Lit=4-R.Number;
            const double Age=FMath::Clamp(double(R.Number)-Remaining,0.,1.);
            R.Accent=1.-.4*Age;
            R.Progress=FMath::Clamp((3.-Remaining)/3.,0.,1.);
        }
        else if(Race.GetPhase()==ERacePhase::Running)
        {
            const double Elapsed=Race.GetElapsed();
            if(!FMath::IsFinite(Elapsed)||Elapsed<0||Elapsed>=1.25)return R;
            R.Visible=true;R.Green=true;R.Lit=3;
            R.Accent=1.-.35*FMath::Clamp(Elapsed/1.25,0.,1.);
            R.Progress=1.-Elapsed/1.25;
        }
        return R;
    }
    enum class EFinishPresentation:uint8 { None, Victory, Second, Third, Fourth };
    struct FFinishHUDPresentation
    {
        EFinishPresentation Kind=EFinishPresentation::None;
        double Reveal=0,Accent=0;
    };
    // Presentation time deliberately continues after the race clock stops.
    // Keyed per race, with no delay or influence on settlement/input.
    class FRaceHUDFinishCue
    {
        FGuid RaceKey;
        double StartedAt=-1,LastAt=-1;
    public:
        FFinishHUDPresentation Sample(const FGuid& Key,const FRaceDirectorState& Race,
            const FRacerProgress* Player,double Now)
        {
            if(!Key.IsValid()||Race.GetPhase()!=ERacePhase::Finished||!Player||
                !Player->Checkpoints.IsFinished()||Player->FinishRank<1||Player->FinishRank>4||
                !FMath::IsFinite(Now)||Now<0)
            {*this=FRaceHUDFinishCue{};return {};}
            if(!(RaceKey==Key)||StartedAt<0||Now<LastAt){RaceKey=Key;StartedAt=Now;}
            LastAt=Now;
            const double T=FMath::Clamp((Now-StartedAt)/.65,0.,1.);
            const double Reveal=1.-(1.-T)*(1.-T);
            const double Accent=1.-.4*FMath::Clamp((Now-StartedAt)/1.4,0.,1.);
            return {static_cast<EFinishPresentation>(Player->FinishRank),Reveal,Accent};
        }
    };
    struct FLapHUDTiming
    {
        double Current=-1,Last=-1,Best=-1,Delta=0;
        bool HasDelta=false;
    };
    inline FLapHUDTiming ReadLapHUDTiming(const FRacerProgress* P,double Elapsed)
    {
        FLapHUDTiming R;
        if(!P||!FMath::IsFinite(Elapsed)||Elapsed<0)return R;
        if(!P->Checkpoints.IsFinished()&&FMath::IsFinite(P->LapStartedAt)&&P->LapStartedAt>=0&&Elapsed>=P->LapStartedAt)
            R.Current=Elapsed-P->LapStartedAt;
        double PreviousBest=-1;
        for(int32 I=0;I<P->LapTimes.Num();++I)
        {
            const double T=P->LapTimes[I];
            if(!FMath::IsFinite(T)||T<=0)continue;
            if(R.Best<0||T<R.Best)R.Best=T;
            if(I+1<P->LapTimes.Num()&&(PreviousBest<0||T<PreviousBest))PreviousBest=T;
        }
        if(!P->LapTimes.IsEmpty()&&FMath::IsFinite(P->LapTimes.Last())&&P->LapTimes.Last()>0)
        {
            R.Last=P->LapTimes.Last();
            if(PreviousBest>0){R.Delta=R.Last-PreviousBest;R.HasDelta=true;}
        }
        return R;
    }
    class FRaceHUDRankCue
    {
        FGuid RaceKey;
        int32 LastRank=0,Change=0;
        double ChangedAt=-1,LastElapsed=-1;
    public:
        int32 Sample(const FGuid& Key,int32 Rank,int32 Count,double Elapsed,bool Running)
        {
            if(!Running||!Key.IsValid()||Rank<1||Rank>Count||!FMath::IsFinite(Elapsed)||Elapsed<0)
            { *this=FRaceHUDRankCue{};return 0; }
            if(!(RaceKey==Key)||LastRank==0||Elapsed<LastElapsed)
            {
                RaceKey=Key;LastRank=Rank;LastElapsed=Elapsed;Change=0;ChangedAt=-1;return 0;
            }
            if(Rank!=LastRank){Change=LastRank-Rank;ChangedAt=Elapsed;LastRank=Rank;}
            LastElapsed=Elapsed;
            return ChangedAt>=0&&Elapsed-ChangedAt<2.?Change:0;
        }
    };
    inline double RaceHUDSpeedKmh(double SpeedCmPerSecond)
    {return FMath::IsFinite(SpeedCmPerSecond)?FMath::Max(0.,SpeedCmPerSecond)*.036:0.;}
    enum class EHUDHealthBand:uint8 { Critical, Warning, Healthy };
    inline EHUDHealthBand HUDHealthBand(double Health,double Maximum)
    {
        const double F=FCombatHUDReadout::Fraction(Health,Maximum);
        return F<=.25?EHUDHealthBand::Critical:F<=.5?EHUDHealthBand::Warning:EHUDHealthBand::Healthy;
    }
}
