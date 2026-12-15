#include "VehicleActionComponent.h"
#include "GameFramework/Actor.h"

bool UVehicleActionComponent::IsAuthoritativeOwner() const
{
    return GetOwner() && GetOwner()->HasAuthority();
}

bool UVehicleActionComponent::InitializeVehicle(const FString& VehicleId)
{
    return IsAuthoritativeOwner() && State.Initialize(VehicleId);
}

void UVehicleActionComponent::SetRaceActionEnabled(bool bEnabled)
{
    if (IsAuthoritativeOwner()) State.SetActive(bEnabled);
}

void UVehicleActionComponent::AdvanceRaceTime(double ActiveRaceSeconds)
{
    if (IsAuthoritativeOwner()) State.Advance(ActiveRaceSeconds);
}

bool UVehicleActionComponent::RequestAction(RagingRacer::EActionSlot Slot, bool bEffectContextValid)
{
    if (!IsAuthoritativeOwner() || !bEffectContextValid || !OnActionActivated.IsBound()) return false;
    const TCHAR* Id = State.TryActivate(Slot);
    if (!Id) return false;
    OnActionActivated.Broadcast(Slot, FName(Id));
    return true;
}

int32 UVehicleActionComponent::RefillAction(RagingRacer::EActionSlot Slot, int32 Amount)
{
    return IsAuthoritativeOwner() ? State.Refill(Slot, Amount) : 0;
}
