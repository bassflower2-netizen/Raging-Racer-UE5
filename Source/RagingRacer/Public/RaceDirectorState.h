#pragma once
#include "RaceCheckpointState.h"

namespace RagingRacer
{
    enum class ERacePhase : uint8 { Idle, Countdown, Running, Finished, Aborted };
    // Bounded, player-only cumulative timing. The reference is one actual
    // completed fastest lap, not a combination of unrelated sector bests.
    struct FRaceSplitTiming
    {
        static constexpr int32 MaxGates=64;
        TArray<double> Current,Best;
        int32 LastGate=INDEX_NONE;
        double LastTime=-1,Delta=0;
        bool HasDelta=false;
        void Cross(int32 Gate,int32 Gates,double LapElapsed)
        {
            if(Gates<2||Gates>MaxGates||Gate<0||Gate>=Gates)return;
            if(Gate==0&&LapElapsed<0){Current=TArray<double>{};return;}
            if(!FMath::IsFinite(LapElapsed)||LapElapsed<0)return;
            const int32 Index=Gate==0?Gates-1:Gate-1;
            if(Index!=Current.Num()||(!Current.IsEmpty()&&LapElapsed<Current.Last()))
            {Current=TArray<double>{};LastGate=INDEX_NONE;LastTime=-1;HasDelta=false;return;}
            Current.Add(LapElapsed);
            LastGate=Gate;LastTime=LapElapsed;HasDelta=Best.Num()==Gates;
            Delta=HasDelta?LapElapsed-Best[Index]:0.;
            if(Gate==0)
            {
                if(LapElapsed>0&&(!HasDelta||LapElapsed<Best.Last()))Best=Current;
                Current=TArray<double>{};
            }
        }
    };
    struct FRacerProgress
    {
        FRaceCheckpointState Checkpoints;
        int32 FinishRank = 0;
        double FinishTime = 0;
        double SectorFraction = 0;
        double LapStartedAt = -1;
        TArray<double> LapTimes;
        FRaceSplitTiming Splits;
        // Last accepted crossing per gate, in race time. Updated only by the
        // director. Never compare the same gate from different laps.
        TArray<double> GateClock;
    };

    // Trusted simulation supplies gate events in chronological order.
    class FRaceDirectorState
    {
        ERacePhase Phase = ERacePhase::Idle;
        TMap<FGuid, FRacerProgress> Racers;
        TArray<FGuid> Grid;
        FGuid Player;
        double Countdown = 0;
        double Elapsed = 0;
        int32 FinishCount = 0;
        int32 GateCount = 0;
    public:
        bool Begin(const TArray<FGuid>& InGrid, const FGuid& InPlayer,
                   int32 Gates, int32 Laps, double CountdownSeconds)
        {
            if (Phase == ERacePhase::Running || Phase == ERacePhase::Countdown ||
                InGrid.IsEmpty() || InGrid.Num() > 64 || !InPlayer.IsValid() ||
                !FMath::IsFinite(CountdownSeconds) || CountdownSeconds < 0 ||
                !InGrid.Contains(InPlayer)) return false;
            TMap<FGuid, FRacerProgress> Candidate;
            for (const FGuid& Id : InGrid)
            {
                if (!Id.IsValid() || Candidate.Contains(Id)) return false;
                FRacerProgress Entry;
                if (!Entry.Checkpoints.Initialize(Gates, Laps)) return false;
                Candidate.Add(Id, Entry);
            }
            Racers = MoveTemp(Candidate);
            Grid = InGrid;
            Player = InPlayer;
            Countdown = CountdownSeconds;
            Elapsed = 0;
            FinishCount = 0;
            GateCount = Gates;
            Phase = Countdown > 0 ? ERacePhase::Countdown : ERacePhase::Running;
            return true;
        }

        ERacePhase GetPhase() const { return Phase; }
        int32 GetGateCount() const { return GateCount; }
        double GetElapsed() const { return Elapsed; }
        double GetCountdown() const { return Countdown; }
        void Advance(double Seconds)
        {
            if (!FMath::IsFinite(Seconds) || Seconds <= 0) return;
            if (Phase == ERacePhase::Countdown)
            {
                const double Used = FMath::Min(Countdown, Seconds);
                Countdown -= Used;
                Seconds -= Used;
                if (Countdown <= 0) Phase = ERacePhase::Running;
            }
            if (Phase == ERacePhase::Running && FMath::IsFinite(Elapsed + Seconds))
                Elapsed += Seconds;
        }

        bool Cross(const FGuid& Racer, int32 Gate, bool bForward, bool bEligible)
        {
            if (Phase != ERacePhase::Running) return false;
            auto* Entry = Racers.Find(Racer);
            if (!Entry || !Entry->Checkpoints.Cross(Gate, bForward, bEligible)) return false;
            Entry->SectorFraction=0;
            if(GateCount<=FRaceSplitTiming::MaxGates)
            {
                if(Gate==Entry->GateClock.Num())Entry->GateClock.Add(Elapsed);
                else if(Entry->GateClock.IsValidIndex(Gate))Entry->GateClock[Gate]=Elapsed;
            }
            if(Racer==Player)
                Entry->Splits.Cross(Gate,GateCount,Entry->LapStartedAt>=0?Elapsed-Entry->LapStartedAt:-1.);
            // Gate zero is the start/finish line; exclude the grid approach.
            if(Gate==0)
            {
                if(Entry->LapStartedAt>=0)Entry->LapTimes.Add(Elapsed-Entry->LapStartedAt);
                Entry->LapStartedAt=Elapsed;
            }
            if (Entry->Checkpoints.IsFinished())
            {
                Entry->FinishRank = ++FinishCount;
                Entry->FinishTime = Elapsed;
                if (Racer == Player) Phase = ERacePhase::Finished;
            }
            return true;
        }

        bool UpdateSectorFraction(const FGuid& Racer,double Fraction,bool bContinuous,bool bEligible)
        {
            auto* Entry=Racers.Find(Racer);
            if(Phase!=ERacePhase::Running||!Entry||Entry->Checkpoints.IsFinished()||!bContinuous||!bEligible||
                !FMath::IsFinite(Fraction)||Fraction<0||Fraction>=1) return false;
            Entry->SectorFraction=Fraction;
            return true;
        }
        const FRacerProgress* Find(const FGuid& Racer) const { return Racers.Find(Racer); }
        // Whole laps of accepted checkpoint progress, not estimated physical
        // distance. Positive means the rival trails the player, consistently
        // with the signed time interval below. Do not compare an unstarted car.
        bool ReadPlayerLapGap(const FGuid& Racer,int32& Laps) const
        {
            if(Phase!=ERacePhase::Running||Racer==Player||GateCount<2)return false;
            const auto* A=Find(Racer);const auto* B=Find(Player);
            if(!A||!B)return false;
            const int64 P=A->Checkpoints.GetProgress(),Q=B->Checkpoints.GetProgress();
            if(P<=0||Q<=0)return false;
            const int64 Gap=(Q-P)/GateCount;
            if(Gap==0)return false;
            // Checkpoint initialization bounds the target to 1000 laps.
            Laps=static_cast<int32>(Gap);return true;
        }
        // Signed rival time minus player time at their last shared gate.
        // A whole lap of separation overwrites the older sample.
        bool ReadPlayerInterval(const FGuid& Racer,double& Seconds) const
        {
            if(Phase!=ERacePhase::Running||Racer==Player||GateCount<2||GateCount>FRaceSplitTiming::MaxGates)return false;
            const auto* A=Find(Racer);
            const auto* B=Find(Player);
            if(!A||!B)return false;
            const int64 P=A->Checkpoints.GetProgress(),Q=B->Checkpoints.GetProgress();
            const int64 Common=FMath::Min(P,Q);
            if(Common<=0||FMath::Max(P,Q)-Common>=GateCount)return false;
            const int32 Gate=static_cast<int32>((Common-1)%GateCount);
            if(!A->GateClock.IsValidIndex(Gate)||!B->GateClock.IsValidIndex(Gate))return false;
            const double Gap=A->GateClock[Gate]-B->GateClock[Gate];
            if(!FMath::IsFinite(Gap))return false;
            Seconds=Gap;
            return true;
        }
        int32 GetRank(const FGuid& Racer) const
        {
            const auto* Entry = Find(Racer);
            if (!Entry) return 0;
            if (Entry->FinishRank > 0) return Entry->FinishRank;
            int32 Rank = 1;
            const int32 GridIndex = Grid.IndexOfByKey(Racer);
            for (int32 I=0; I<Grid.Num(); ++I)
            {
                if (I == GridIndex) continue;
                const auto& Other = Racers.FindChecked(Grid[I]);
                if (Other.FinishRank > 0 ||
                    Other.Checkpoints.GetProgress() > Entry->Checkpoints.GetProgress() ||
                    (Other.Checkpoints.GetProgress() == Entry->Checkpoints.GetProgress() &&
                        (Other.SectorFraction > Entry->SectorFraction || (Other.SectorFraction == Entry->SectorFraction && I < GridIndex))))
                    ++Rank;
            }
            return Rank;
        }
        void Abort()
        {
            if (Phase == ERacePhase::Running || Phase == ERacePhase::Countdown)
                Phase = ERacePhase::Aborted;
        }
    };
}
