#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    // Ordered directed gates: start grid is before gate zero. First crossing
    // starts lap one; subsequent complete circuits count toward the finish.
    class FRaceCheckpointState
    {
        int32 GateCount = 0;
        int32 LapTarget = 0;
        int32 NextGate = 0;
        int32 CompletedLaps = 0;
        bool bStarted = false;
        bool bFinished = false;
    public:
        bool Initialize(int32 InGates, int32 InLaps)
        {
            if (InGates < 2 || InGates > 4096 || InLaps < 1 || InLaps > 1000) return false;
            *this = FRaceCheckpointState();
            GateCount = InGates;
            LapTarget = InLaps;
            return true;
        }
        bool Cross(int32 Gate, bool bForward, bool bEligible)
        {
            if (!bEligible || !bForward || bFinished || GateCount == 0 || Gate != NextGate) return false;
            if (Gate == 0)
            {
                if (bStarted)
                {
                    ++CompletedLaps;
                    if (CompletedLaps == LapTarget) bFinished = true;
                }
                else bStarted = true;
            }
            NextGate = (NextGate + 1) % GateCount;
            return true;
        }
        int32 GetNextGate() const { return NextGate; }
        int32 GetCompletedLaps() const { return CompletedLaps; }
        bool IsFinished() const { return bFinished; }
        // Integer progress used before continuous sector projection is available.
        int64 GetProgress() const
        {
            if (!bStarted) return 0;
            if (bFinished) return int64(LapTarget) * GateCount + 1;
            return int64(CompletedLaps) * GateCount + (NextGate == 0 ? GateCount : NextGate);
        }
    };
}
