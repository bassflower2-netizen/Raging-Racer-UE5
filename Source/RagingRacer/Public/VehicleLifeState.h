#pragma once
#include "CoreMinimal.h"

namespace RagingRacer
{
    enum class ELifePhase : uint8 { Inactive, Alive, Destroyed };
    enum class EHealthChange : uint8 { Ignored, Damaged, Destroyed };

    // Isolated lifecycle; the race director supplies active race time and actual world transforms.
    class FVehicleLifeState
    {
        ELifePhase Phase = ELifePhase::Inactive;
        double Capacity = 0.0;
        double Health = 0.0;
        double Elapsed = 0.0;
        FTransform DestructionTransform = FTransform::Identity;
        uint64 LifeId = 0;
    public:
        static constexpr double RespawnSeconds = 1.0;
        bool Initialize(double MaxHealth)
        {
            Phase = ELifePhase::Inactive;
            Capacity = Health = Elapsed = 0.0;
            LifeId = 0;
            DestructionTransform = FTransform::Identity;
            if (!FMath::IsFinite(MaxHealth) || MaxHealth <= 0.0) return false;
            Capacity = Health = MaxHealth;
            LifeId = 1;
            Phase = ELifePhase::Alive;
            return true;
        }
        bool SetInitialCapacity(double MaxHealth)
        {
            if (Phase!=ELifePhase::Alive || LifeId!=1 || Health!=Capacity || !FMath::IsFinite(MaxHealth) || MaxHealth<=0) return false;
            Capacity=Health=MaxHealth;
            return true;
        }
        void EndRace() { Phase = ELifePhase::Inactive; Elapsed = 0.0; }
        ELifePhase GetPhase() const { return Phase; }
        double GetHealth() const { return Health; }
        uint64 GetLifeId() const { return LifeId; }
        EHealthChange ApplyDamage(double Amount, const FTransform& WorldTransform)
        {
            if (Phase != ELifePhase::Alive || !FMath::IsFinite(Amount) || Amount <= 0.0 || WorldTransform.ContainsNaN())
                return EHealthChange::Ignored;
            Health = FMath::Max(0.0, Health - Amount);
            if (Health > 0.0) return EHealthChange::Damaged;
            Phase = ELifePhase::Destroyed;
            DestructionTransform = WorldTransform;
            Elapsed = 0.0;
            return EHealthChange::Destroyed;
        }
        double Repair(double Amount)
        {
            if (Phase != ELifePhase::Alive || !FMath::IsFinite(Amount) || Amount <= 0.0) return 0.0;
            const double Added = FMath::Min(Amount, Capacity - Health);
            Health += Added;
            return Added;
        }
        // True only once on the respawn transition. The caller must restore the exact
        // transform, resolve overlap without relocation, and preserve race progress.
        bool Advance(double ActiveRaceSeconds, FTransform& OutRespawn)
        {
            if (Phase != ELifePhase::Destroyed || !FMath::IsFinite(ActiveRaceSeconds) || ActiveRaceSeconds <= 0.0)
                return false;
            Elapsed += ActiveRaceSeconds;
            // A sequence of fixed simulation steps can sum just below one second
            // in double precision (e.g. ten 0.1 s steps). Do not defer by a tick.
            constexpr double RespawnRoundingTolerance = 1.e-12;
            if (Elapsed < RespawnSeconds - RespawnRoundingTolerance) return false;
            OutRespawn = DestructionTransform;
            Health = Capacity;
            ++LifeId;
            Phase = ELifePhase::Alive;
            return true;
        }
    };
}
