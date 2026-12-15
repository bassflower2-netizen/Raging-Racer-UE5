#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VehicleActionState.h"
#include "VehicleDamageRules.h"
#include "VehicleActionComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FRacerActionActivated, RagingRacer::EActionSlot, FName);

// Local authoritative action resource adapter. Effect consumers are not implemented yet.
UCLASS(ClassGroup=(Racing), meta=(BlueprintSpawnableComponent))
class RAGINGRACER_API UVehicleActionComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    bool InitializeVehicle(const FString& VehicleId);
    bool SetFireRate(double Multiplier) { return IsAuthoritativeOwner() && !bRaceEnabled && State.SetFireRate(Multiplier); }
    void SetRaceActionEnabled(bool bEnabled);
    void AdvanceRaceTime(double ActiveRaceSeconds);
    bool RequestAction(RagingRacer::EActionSlot Slot, const RagingRacer::FEffectContext& Context, bool bConsumerReady);
    int32 RefillAction(RagingRacer::EActionSlot Slot, int32 Amount);
    const RagingRacer::FVehicleActionState& GetState() const { return State; }
    const RagingRacer::FVehicleEffectState& GetEffects() const { return Effects; }
    bool ConsumeSingleHitGuard();
    bool TryResolveIncomingDamage(const RagingRacer::FDamageEvent& Event, double& OutDamage);
    FRacerActionActivated OnActionActivated;
private:
    bool IsAuthoritativeOwner() const;
    RagingRacer::FVehicleActionState State;
    RagingRacer::FVehicleEffectState Effects;
    bool bRaceEnabled = false;
};
