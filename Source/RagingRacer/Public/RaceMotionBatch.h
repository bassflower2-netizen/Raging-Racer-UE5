#pragma once
#include "RaceDirectorState.h"
#include "RaceGateGeometry.h"

namespace RagingRacer
{
    struct FRacerMotion
    {
        FGuid Racer;
        FVector Previous = FVector::ZeroVector;
        FVector Current = FVector::ZeroVector;
        bool bContinuous = false;
        bool bEligible = false;
        double MotionFraction = 1.0;
    };

    // One collision-resolved linear motion segment per racer per simulation step.
    // Caller splits steps at collisions, respawns and eligibility transitions.
    class FRaceMotionBatch
    {
        struct FCrossing
        {
            FGuid Racer;
            int32 Gate;
            int32 InputOrder;
            double Alpha;
        };
    public:
        static bool Advance(FRaceDirectorState& Director,
            const TArray<FRaceGateGeometry>& Gates, const TArray<FRacerMotion>& Motions,
            double Seconds)
        {
            if (!FMath::IsFinite(Seconds) || Seconds <= 0 ||
                Gates.Num() < 2 || Gates.Num() > 4096 || Motions.Num() > 64 ||
                Director.GetGateCount() != Gates.Num()) return false;
            for (const auto& Gate : Gates) if (!Gate.IsValid()) return false;
            TSet<FGuid> Seen;
            TArray<FCrossing> Events;
            for (int32 I=0; I<Motions.Num(); ++I)
            {
                const auto& M = Motions[I];
                if (!Director.Find(M.Racer) || Seen.Contains(M.Racer) ||
                    M.Previous.ContainsNaN() || M.Current.ContainsNaN() ||
                    !FMath::IsFinite(M.MotionFraction) || M.MotionFraction < 0 || M.MotionFraction > 1) return false;
                Seen.Add(M.Racer);
                if (!M.bEligible || !M.bContinuous || M.MotionFraction == 0) continue;
                for (int32 G=0; G<Gates.Num(); ++G)
                {
                    double Alpha = 0;
                    if (Gates[G].Sweep(M.Previous, M.Current, true, Alpha))
                        Events.Add({M.Racer, G, I, Alpha * M.MotionFraction});
                }
            }
            // Countdown motion is never credited. Split at green before moving.
            if (Director.GetPhase() != ERacePhase::Running)
            {
                Director.Advance(Seconds);
                return true;
            }
            Events.Sort([](const FCrossing& A, const FCrossing& B)
            {
                if (A.Alpha != B.Alpha) return A.Alpha < B.Alpha;
                if (A.InputOrder != B.InputOrder) return A.InputOrder < B.InputOrder;
                return A.Gate < B.Gate;
            });
            double Last = 0;
            for (const auto& Event : Events)
            {
                Director.Advance((Event.Alpha - Last) * Seconds);
                Director.Cross(Event.Racer, Event.Gate, true, true);
                Last = Event.Alpha;
                if (Director.GetPhase() != ERacePhase::Running) return true;
            }
            Director.Advance((1.0 - Last) * Seconds);
            return true;
        }
    };
}
