#include "VehicleActionComponent.h"
#include "GameFramework/Actor.h"

bool UVehicleActionComponent::IsAuthoritativeOwner() const
{
    return GetOwner() && GetOwner()->HasAuthority();
}

bool UVehicleActionComponent::InitializeVehicle(const FString& VehicleId)
{
    if (!IsAuthoritativeOwner()) return false;
    bRaceEnabled = false;
    const bool bValid = State.Initialize(VehicleId);
    Effects.Initialize(VehicleId);
    return bValid;
}

void UVehicleActionComponent::SetRaceActionEnabled(bool bEnabled)
{
    if (!IsAuthoritativeOwner()) return;
    bRaceEnabled = bEnabled;
    State.SetActive(bEnabled);
    if (!bEnabled) Effects.Clear();
}

void UVehicleActionComponent::AdvanceRaceTime(double ActiveRaceSeconds)
{
    if (!IsAuthoritativeOwner() || !bRaceEnabled) return;
    State.Advance(ActiveRaceSeconds);
    Effects.Advance(ActiveRaceSeconds);
}

bool UVehicleActionComponent::RequestAction(RagingRacer::EActionSlot Slot, const RagingRacer::FEffectContext& Context, bool bConsumerReady)
{
    if (!IsAuthoritativeOwner() || !bConsumerReady || !OnActionActivated.IsBound() || !Effects.CanStart(Slot, Context)) return false;
    const TCHAR* Id = State.TryActivate(Slot);
    if (!Id) return false;
    Effects.Start(Slot, Context);
    OnActionActivated.Broadcast(Slot, FName(Id));
    return true;
}

int32 UVehicleActionComponent::RefillAction(RagingRacer::EActionSlot Slot, int32 Amount)
{
    return IsAuthoritativeOwner() ? State.Refill(Slot, Amount) : 0;
}

bool UVehicleActionComponent::ConsumeSingleHitGuard()
{
    return IsAuthoritativeOwner() && bRaceEnabled && Effects.ConsumeSingleHitGuard();
}

bool UVehicleActionComponent::TryResolveIncomingDamage(const RagingRacer::FDamageEvent& Event, double& OutDamage)
{
    OutDamage = 0.0;
    if (!IsAuthoritativeOwner() || !bRaceEnabled || !FMath::IsFinite(Event.Amount) || Event.Amount <= 0.0) return false;
    OutDamage = RagingRacer::ResolveVehicleDamage(Effects, Event);
    return true;
}
