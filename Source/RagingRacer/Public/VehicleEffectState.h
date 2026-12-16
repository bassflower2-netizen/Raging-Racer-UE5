#pragma once
#include "VehicleEffectCatalog.h"

namespace RagingRacer
{
    // Tracks active self-effects only. Projectile/hazard spawning and physical modifiers
    // are separate consumers; this state never claims that they have been applied.
    class FVehicleEffectState
    {
        FString VehicleId;
        double Remaining[4] = {};
    public:
        bool Initialize(const FString& Id)
        {
            VehicleId = FindLoadout(Id) ? Id : FString();
            Clear();
            return !VehicleId.IsEmpty();
        }
        void Clear()
        {
            for (double& T : Remaining) T = 0.0;
        }
        bool CanStart(EActionSlot Slot, const FEffectContext& Context) const
        {
            const auto* Profile = FindEffect(VehicleId, Slot);
            return Profile && Remaining[static_cast<uint8>(Slot)] <= 0.0
                && CanTriggerEffect(*Profile, Context);
        }
        bool Start(EActionSlot Slot, const FEffectContext& Context)
        {
            if (!CanStart(Slot, Context)) return false;
            const auto* Profile = FindEffect(VehicleId, Slot);
            Remaining[static_cast<uint8>(Slot)] = Profile->DurationSeconds;
            return true;
        }
        void Advance(double Seconds)
        {
            if (!FMath::IsFinite(Seconds) || Seconds <= 0.0) return;
            for (double& T : Remaining) T = FMath::Max(0.0, T - Seconds);
        }
        double GetRemaining(EActionSlot Slot) const
        {
            const uint8 S=static_cast<uint8>(Slot);
            return S<4?Remaining[S]:0.;
        }
        bool IsActive(EActionSlot Slot) const
        {
            return GetRemaining(Slot)>0.;
        }
        bool HasEffect(EEffectKind Kind) const
        {
            for (uint8 S = 0; S < 4; ++S)
            {
                const auto Slot = static_cast<EActionSlot>(S);
                const auto* Profile = FindEffect(VehicleId, Slot);
                if (Profile && Profile->Kind == Kind && IsActive(Slot)) return true;
            }
            return false;
        }
        bool ConsumeSingleHitGuard()
        {
            if (!HasEffect(EEffectKind::SingleHitGuard)) return false;
            Remaining[static_cast<uint8>(EActionSlot::Defense)] = 0.0;
            return true;
        }
    };
}
