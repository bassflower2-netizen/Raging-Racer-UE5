#pragma once
#include "CoreMinimal.h"
namespace RagingRacer
{
    enum class EActionSlot : uint8 { Forward, Rear, Special, Defense, Count };
    struct FVehicleLoadout
    {
        const TCHAR* VehicleId;
        const TCHAR* Actions[4];
    };
    // Provisional action identities; no effect implementation or final balance.
    inline constexpr FVehicleLoadout VehicleLoadouts[] = {
        { TEXT("V01"), { TEXT("MicroRocket"), TEXT("TitaniumCaltrops"), TEXT("DuneBoost"), TEXT("HeatDiffuser") } },
        { TEXT("V02"), { TEXT("CryoPulse"), TEXT("NitrogenMine"), TEXT("IceAnchor"), TEXT("ReactiveArmor") } },
        { TEXT("V03"), { TEXT("HeavyPlasma"), TEXT("TarSpray"), TEXT("MudSurge"), TEXT("SplitterGuard") } },
        { TEXT("V04"), { TEXT("RocketSalvo"), TEXT("ProximityMine"), TEXT("ThermalOverdrive"), TEXT("CeramicBarrier") } },
        { TEXT("V05"), { TEXT("BowLaser"), TEXT("EMPMine"), TEXT("HydroJet"), TEXT("WaterCurtain") } },
        { TEXT("V06"), { TEXT("RotaryPlasma"), TEXT("KineticNails"), TEXT("HoverLift"), TEXT("WingShield") } },
        { TEXT("V07"), { TEXT("AcidPlasma"), TEXT("CorrosiveTrail"), TEXT("PurgeDrive"), TEXT("SacrificialArmor") } },
        { TEXT("V08"), { TEXT("HeavyGuidedRocket"), TEXT("GravityMine"), TEXT("GravityAnchor"), TEXT("ReactiveTiles") } },
        { TEXT("V09"), { TEXT("CuttingLaser"), TEXT("SporeOil"), TEXT("SporeCloak"), TEXT("VineGuard") } },
        { TEXT("V10"), { TEXT("RapidRocket"), TEXT("DriftNails"), TEXT("SuspensionJump"), TEXT("RollCageBrace") } },
        { TEXT("V11"), { TEXT("VacuumPlasma"), TEXT("MagneticMine"), TEXT("RCSReturn"), TEXT("MeteorShield") } },
        { TEXT("V12"), { TEXT("PulseBattery"), TEXT("FireOilMine"), TEXT("UrbanDash"), TEXT("RamPlates") } },
    };
    inline const FVehicleLoadout* FindLoadout(const FString& VehicleId)
    {
        for (const auto& Loadout : VehicleLoadouts)
        {
            if (VehicleId == Loadout.VehicleId) return &Loadout;
        }
        return nullptr;
    }
    inline const TCHAR* ActionId(const FVehicleLoadout& Loadout, EActionSlot Slot)
    {
        const auto Index = static_cast<uint8>(Slot);
        return Index < static_cast<uint8>(EActionSlot::Count) ? Loadout.Actions[Index] : nullptr;
    }
}
