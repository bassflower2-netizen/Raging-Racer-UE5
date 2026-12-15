#include "VehicleCombatComponent.h"
#include "VehicleActionComponent.h"
#include "GameFramework/Actor.h"

bool UVehicleCombatComponent::HasAuthority() const
{
    return GetOwner() && GetOwner()->HasAuthority();
}

bool UVehicleCombatComponent::InitializeRace(const FString& VehicleId, double MaxHealth)
{
    if (!HasAuthority()) return false;
    EndRace();
    Actions = GetOwner()->FindComponentByClass<UVehicleActionComponent>();
    if (!Actions || !Actions->InitializeVehicle(VehicleId) || !Life.Initialize(MaxHealth))
    {
        Life.EndRace();
        return false;
    }
    bRaceInitialized = true;
    return true;
}

void UVehicleCombatComponent::EndRace()
{
    if (!HasAuthority()) return;
    bRaceInitialized = false;
    bCombatEnabled = false;
    Life.EndRace();
    if (IsValid(Actions.Get())) Actions->SetRaceActionEnabled(false);
}

bool UVehicleCombatComponent::EnableCombat()
{
    if (!HasAuthority() || !bRaceInitialized || !IsValid(Actions.Get()) ||
        Life.GetPhase() != RagingRacer::ELifePhase::Alive) return false;
    bCombatEnabled = true;
    Actions->SetRaceActionEnabled(true);
    return true;
}

RagingRacer::EHealthChange UVehicleCombatComponent::ReceiveDamage(const RagingRacer::FDamageEvent& Event)
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bCombatEnabled || !IsValid(Actions.Get()) ||
        Life.GetPhase() != ELifePhase::Alive) return EHealthChange::Ignored;
    const FTransform Current = GetOwner()->GetActorTransform();
    if (Current.ContainsNaN()) return EHealthChange::Ignored;
    double Damage = 0.0;
    if (!Actions->TryResolveIncomingDamage(Event, Damage)) return EHealthChange::Ignored;
    const auto Result = Life.ApplyDamage(Damage, Current);
    if (Result == EHealthChange::Destroyed)
    {
        bCombatEnabled = false;
        Actions->SetRaceActionEnabled(false);
        OnDestroyed.Broadcast(Life.GetLifeId());
    }
    return Result;
}

double UVehicleCombatComponent::Repair(double Amount)
{
    return HasAuthority() && bCombatEnabled ? Life.Repair(Amount) : 0.0;
}

void UVehicleCombatComponent::AdvanceRaceTime(double Seconds)
{
    if (!HasAuthority() || !bRaceInitialized || !IsValid(Actions.Get())) return;
    if (bCombatEnabled)
    {
        Actions->AdvanceRaceTime(Seconds);
        return;
    }
    // No automatic logical respawn without a registered world-transform consumer.
    if (!OnRespawnDue.IsBound()) return;
    FTransform Spawn;
    if (Life.Advance(Seconds, Spawn)) OnRespawnDue.Broadcast(Spawn);
}
