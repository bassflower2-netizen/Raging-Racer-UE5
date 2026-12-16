#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    // Fixed-size, integer-millisecond contract for future save/journal
    // migration. No inferred legacy records. Optional timing must never
    // block the existing settlement of legitimate points or credits.
    inline constexpr int32 MaxRecordedRaceMs=24*60*60*1000;
    inline constexpr int32 MaxRecordedRaces=200000;
    // Optional fixed-width reference for one actual completed lap. A layout
    // revision is mandatory: equal gate counts do not establish compatibility.
    inline constexpr int32 MaxSavedSplitGates=64;
    struct FSavedLapSplits
    {
        int32 LayoutRevision=0,GateCount=0;
        int32 CumulativeMs[MaxSavedSplitGates]={};
        bool IsValid()const
        {
            if(GateCount==0)
            {
                if(LayoutRevision!=0)return false;
                for(int32 Ms:CumulativeMs)if(Ms!=0)return false;
                return true;
            }
            if(LayoutRevision<=0||GateCount<2||GateCount>MaxSavedSplitGates)return false;
            int32 Previous=0;
            for(int32 I=0;I<MaxSavedSplitGates;++I)
            {
                const int32 Ms=CumulativeMs[I];
                if(I>=GateCount){if(Ms!=0)return false;continue;}
                if(Ms<Previous||Ms<0||Ms>MaxRecordedRaceMs)return false;
                Previous=Ms;
            }
            return Previous>0;
        }
        bool Equals(const FSavedLapSplits& Other)const
        {
            if(LayoutRevision!=Other.LayoutRevision||GateCount!=Other.GateCount)return false;
            for(int32 I=0;I<MaxSavedSplitGates;++I)if(CumulativeMs[I]!=Other.CumulativeMs[I])return false;
            return true;
        }
        int32 LapMs()const {return IsValid()&&GateCount>0?CumulativeMs[GateCount-1]:0;}
        bool Matches(int32 Revision,int32 Gates)const
        {return GateCount>0&&IsValid()&&LayoutRevision==Revision&&GateCount==Gates;}
    };
    inline bool MakeSavedLapSplits(int32 Revision,const TArray<double>& Cumulative,
        int32 ExpectedLapMs,FSavedLapSplits& Out)
    {
        if(Revision<=0||Cumulative.Num()<2||Cumulative.Num()>MaxSavedSplitGates||ExpectedLapMs<=0)return false;
        FSavedLapSplits Candidate;
        Candidate.LayoutRevision=Revision;Candidate.GateCount=Cumulative.Num();
        double Previous=0;
        for(int32 I=0;I<Cumulative.Num();++I)
        {
            const double T=Cumulative[I];
            if(!FMath::IsFinite(T)||T<Previous||T>86400.)return false;
            Candidate.CumulativeMs[I]=int32(T*1000.+.5);
            Previous=T;
        }
        if(!Candidate.IsValid()||Candidate.LapMs()!=ExpectedLapMs)return false;
        Out=Candidate;return true;
    }
    inline bool ReadSavedSplitDelta(const FSavedLapSplits& Ref,int32 Revision,int32 Gates,
        int32 Gate,double CumulativeSeconds,int32& Out)
    {
        if(!Ref.Matches(Revision,Gates)||Gate<0||Gate>=Gates||
            !FMath::IsFinite(CumulativeSeconds)||CumulativeSeconds<0||CumulativeSeconds>86400.)return false;
        const int32 Index=Gate==0?Gates-1:Gate-1;
        Out=int32(CumulativeSeconds*1000.+.5)-Ref.CumulativeMs[Index];return true;
    }
    struct FRecordedRaceTiming
    {
        int32 Rank=0;
        int32 RaceMs=0;
        int32 BestLapMs=0;
        FSavedLapSplits Split={};
        bool IsValid()const
        {
            return Rank>=1&&Rank<=4&&RaceMs>0&&RaceMs<=MaxRecordedRaceMs&&
                BestLapMs>0&&int64(BestLapMs)*3<=int64(RaceMs)+2&&
                Split.IsValid()&&(Split.GateCount==0||Split.LapMs()==BestLapMs);
        }
    };
    inline bool RaceTimeMilliseconds(double Seconds,int32& Out)
    {
        if(!FMath::IsFinite(Seconds)||Seconds<.001||Seconds>86400.)return false;
        Out=int32(Seconds*1000.+.5);
        return Out>0&&Out<=MaxRecordedRaceMs;
    }
    inline bool MakeRecordedRaceTiming(int32 Rank,double Finish,const TArray<double>& Laps,FRecordedRaceTiming& Out)
    {
        if(Rank<1||Rank>4||Laps.Num()!=3)return false;
        FRecordedRaceTiming Result;
        Result.Rank=Rank;
        if(!RaceTimeMilliseconds(Finish,Result.RaceMs))return false;
        int64 Sum=0;
        for(double Lap:Laps)
        {
            int32 Ms=0;
            if(!RaceTimeMilliseconds(Lap,Ms))return false;
            Sum+=Ms;
            if(Result.BestLapMs==0||Ms<Result.BestLapMs)Result.BestLapMs=Ms;
        }
        // Elapsed race time includes the initial approach to gate zero,
        // whereas completed lap times do not. Allow 2 ms of rounding error.
        if(Sum>int64(Result.RaceMs)+2||!Result.IsValid())return false;
        Out=Result;return true;
    }
    struct FCareerTrackRecords
    {
        int32 Finishes=0,Wins=0,Podiums=0,BestRaceMs=0,BestLapMs=0;
        int64 TotalRaceMs=0;
        FSavedLapSplits Split={};
        bool IsValid()const
        {
            if(Finishes<0||Finishes>MaxRecordedRaces||Wins<0||Podiums<Wins||Podiums>Finishes)return false;
            if(!Split.IsValid())return false;
            if(Finishes==0)return BestRaceMs==0&&BestLapMs==0&&TotalRaceMs==0&&Split.GateCount==0;
            if(Split.GateCount>0&&Split.LapMs()<BestLapMs)return false;
            return BestRaceMs>0&&BestRaceMs<=MaxRecordedRaceMs&&BestLapMs>0&&
                int64(BestLapMs)*3<=int64(BestRaceMs)+2&&
                TotalRaceMs>=int64(BestRaceMs)*Finishes&&
                TotalRaceMs<=int64(MaxRecordedRaceMs)*Finishes;
        }
        // Caller must invoke exactly once, inside the unique race settlement.
        // This value type deliberately has no disk or reward side effects.
        bool Record(const FRecordedRaceTiming& Timing)
        {
            if(!IsValid()||!Timing.IsValid()||Finishes>=MaxRecordedRaces)return false;
            FCareerTrackRecords Candidate=*this;
            ++Candidate.Finishes;
            if(Timing.Rank==1)++Candidate.Wins;
            if(Timing.Rank<=3)++Candidate.Podiums;
            if(Candidate.BestRaceMs==0||Timing.RaceMs<Candidate.BestRaceMs)Candidate.BestRaceMs=Timing.RaceMs;
            if(Candidate.BestLapMs==0||Timing.BestLapMs<Candidate.BestLapMs)Candidate.BestLapMs=Timing.BestLapMs;
            Candidate.TotalRaceMs+=Timing.RaceMs;
            // Keep the fastest recorded reference on the current layout.
            // Legacy aggregate bests may predate split capture.
            if(Timing.Split.GateCount>0&&(!Candidate.Split.Matches(Timing.Split.LayoutRevision,Timing.Split.GateCount)||
                Timing.Split.LapMs()<Candidate.Split.LapMs()))Candidate.Split=Timing.Split;
            if(!Candidate.IsValid())return false;
            *this=Candidate;return true;
        }
    };
    // Compare completed laps only, using the same rounding as the save codec.
    inline bool SavedLapDeltaMs(const FCareerTrackRecords& Before,double Lap,int32& Out)
    {
        int32 Ms=0;
        if(!Before.IsValid()||Before.Finishes==0||!RaceTimeMilliseconds(Lap,Ms))return false;
        Out=Ms-Before.BestLapMs;return true;
    }
    struct FTrackRecordNotice
    {
        bool First=false,Race=false,Lap=false;
    };
    inline FTrackRecordNotice ReadTrackRecordNotice(const FCareerTrackRecords& Before,
        const FCareerTrackRecords& Saved,const FRecordedRaceTiming& Timing,bool Confirmed)
    {
        // Require an exact one-record transition from the frozen baseline.
        // If a concurrent profile update intervened, suppress the accolade.
        auto Expected=Before;
        if(!Confirmed||!Expected.Record(Timing)||!Saved.IsValid()||
            Saved.Finishes!=Expected.Finishes||Saved.Wins!=Expected.Wins||
            Saved.Podiums!=Expected.Podiums||Saved.TotalRaceMs!=Expected.TotalRaceMs||
            Saved.BestRaceMs!=Expected.BestRaceMs||Saved.BestLapMs!=Expected.BestLapMs||
            !Saved.Split.Equals(Expected.Split))return {};
        if(Before.Finishes==0)return {true,false,false};
        return {false,Timing.RaceMs<Before.BestRaceMs,Timing.BestLapMs<Before.BestLapMs};
    }
}
