#pragma once
#include "VehicleLoadouts.h"

namespace RagingRacer
{
    struct FActionConfig
    {
        int32 Capacity;
        double CooldownSeconds;
    };
    // Provisional shared resource settings; per-chassis tuning follows.
    inline constexpr FActionConfig DefaultActionConfigs[] = {
        {12, 0.4}, {6, 1.0}, {3, 5.0}, {3, 6.0}
    };

    class FVehicleActionState
    {
        const FVehicleLoadout* Loadout = nullptr;
        int32 Charges[4] = {};
        double Remaining[4] = {};
        bool bActive = false;
        double FireRate=1.0;
        static bool ValidSlot(EActionSlot Slot)
        {
            return static_cast<uint8>(Slot) < 4;
        }
    public:
        bool Initialize(const FString& VehicleId)
        {
            Loadout = FindLoadout(VehicleId);
            bActive = false;
            FireRate=1.0;
            for (int32 I = 0; I < 4; ++I)
            {
                Charges[I] = Loadout ? DefaultActionConfigs[I].Capacity : 0;
                Remaining[I] = 0.0;
            }
            return Loadout != nullptr;
        }
        bool SetFireRate(double Multiplier)
        {
            if(bActive || !Loadout || !FMath::IsFinite(Multiplier) || Multiplier<=0 || Multiplier>2) return false;
            FireRate=Multiplier;
            return true;
        }
        void SetActive(bool bEnabled) { bActive = bEnabled && Loadout != nullptr; }
        int32 GetCharges(EActionSlot Slot) const
        {
            return ValidSlot(Slot) ? Charges[static_cast<uint8>(Slot)] : 0;
        }
        double GetRemaining(EActionSlot Slot) const
        {
            return ValidSlot(Slot) ? Remaining[static_cast<uint8>(Slot)] : 0.0;
        }
        int32 GetCapacity(EActionSlot Slot) const
        {
            return Loadout && ValidSlot(Slot) ? DefaultActionConfigs[static_cast<uint8>(Slot)].Capacity : 0;
        }
        double GetCooldownDuration(EActionSlot Slot) const
        {
            if(!Loadout || !ValidSlot(Slot))return 0;
            const uint8 I=static_cast<uint8>(Slot);
            return DefaultActionConfigs[I].CooldownSeconds/(I<2?FireRate:1.0);
        }
        bool CanActivate(EActionSlot Slot) const
        {
            return bActive && Loadout && ValidSlot(Slot) && GetCharges(Slot) > 0 && GetRemaining(Slot) <= 0.0;
        }
        // Caller validates effect context before consuming; returns identity for later dispatch.
        const TCHAR* TryActivate(EActionSlot Slot)
        {
            if (!CanActivate(Slot)) return nullptr;
            const uint8 I = static_cast<uint8>(Slot);
            --Charges[I];
            Remaining[I] = GetCooldownDuration(Slot);
            return ActionId(*Loadout, Slot);
        }
        void Advance(double ActiveRaceSeconds)
        {
            if (!bActive || !FMath::IsFinite(ActiveRaceSeconds) || ActiveRaceSeconds <= 0.0) return;
            for (double& Time : Remaining) Time = FMath::Max(0.0, Time - ActiveRaceSeconds);
        }
        int32 Refill(EActionSlot Slot, int32 Amount)
        {
            if (!bActive || !ValidSlot(Slot) || Amount <= 0) return 0;
            const uint8 I = static_cast<uint8>(Slot);
            const int32 Added = FMath::Min(Amount, DefaultActionConfigs[I].Capacity - Charges[I]);
            Charges[I] += Added;
            return Added;
        }
    };
}
