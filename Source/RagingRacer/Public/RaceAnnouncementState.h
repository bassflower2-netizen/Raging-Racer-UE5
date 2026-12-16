#pragma once
#include "RaceAudioSynthesis.h"
#include "RaceDirectorState.h"
namespace RagingRacer
{
    // One local feedback event at a time; timing uses simulation time.
    class FRaceAnnouncementState
    {
        int32 StableRank=0,PendingRank=0;
        double PendingSince=0,NextRankCue=0;
        bool FinalLapAnnounced=false;
    public:
        void Reset(){*this=FRaceAnnouncementState{};}
        bool Sample(const FRaceDirectorState& Race,const FGuid& Player,int32 Count,int32 Laps,ERaceSound& Out)
        {
            if(Race.GetPhase()!=ERacePhase::Running)return false;
            const auto* Progress=Race.Find(Player);
            const int32 Rank=Race.GetRank(Player);
            const double Now=Race.GetElapsed();
            if(!Progress||Rank<1||Rank>Count||Laps<2||!FMath::IsFinite(Now))return false;
            if(StableRank==0){StableRank=PendingRank=Rank;PendingSince=Now;}
            if(PendingRank!=Rank){PendingRank=Rank;PendingSince=Now;}
            if(!FinalLapAnnounced&&Progress->Checkpoints.GetCompletedLaps()==Laps-1)
            {
                FinalLapAnnounced=true;StableRank=Rank;NextRankCue=Now+1.5;
                Out=ERaceSound::FinalLap;return true;
            }
            if(PendingRank==StableRank||Now-PendingSince<.35)return false;
            if(Now<NextRankCue||Now<1.25)return false;
            Out=PendingRank<StableRank?ERaceSound::PositionGain:ERaceSound::PositionLoss;
            StableRank=PendingRank;NextRankCue=Now+1.5;return true;
        }
    };
    inline bool ReadFinishAnnouncement(const FRaceDirectorState& Race,const FGuid& Player,ERaceSound& Out)
    {
        if(Race.GetPhase()!=ERacePhase::Finished)return false;
        const auto* P=Race.Find(Player);
        if(!P||!P->Checkpoints.IsFinished()||P->FinishRank<=0)return false;
        Out=P->FinishRank==1?ERaceSound::Victory:ERaceSound::Finish;return true;
    }
}
