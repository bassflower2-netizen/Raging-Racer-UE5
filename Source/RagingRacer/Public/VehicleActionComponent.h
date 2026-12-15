#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VehicleActionState.h"
#include "VehicleActionComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FRacerActionActivated, RagingRacer::EActionSlot, FName);

// Local authoritative action resource adapter. Effect consumers are not implemented yet.
UCLASS(ClassGroup=(Racing), meta=(BlueprintSpawnableComponent))
class RAGINGRACER_API UVehicleActionComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    bool InitializeVehicle(const FString& VehicleId);
    void SetRaceActionEnabled(bool bEnabled);
    void AdvanceRaceTime(double ActiveRaceSeconds);
    bool RequestAction(RagingRacer::EActionSlot Slot, bool bEffectContextValid);
    int32 RefillAction(RagingRacer::EActionSlot Slot, int32 Amount);
    const RagingRacer::FVehicleActionState& GetState() const { return State; }
    FRacerActionActivated OnActionActivated;
private:
    bool IsAuthoritativeOwner() const;
    RagingRacer::FVehicleActionState State;
};
