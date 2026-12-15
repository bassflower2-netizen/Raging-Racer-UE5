#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VehicleLifeState.h"
#include "VehicleDamageRules.h"
#include "VehicleCombatComponent.generated.h"

class UVehicleActionComponent;
DECLARE_MULTICAST_DELEGATE_OneParam(FRacerDestroyed, uint64);
DECLARE_MULTICAST_DELEGATE_OneParam(FRacerRespawnDue, const FTransform&);

// Race director adapter. The owner must apply respawn transforms and acknowledge
// readiness before enabling combat again. No automatic movement or replication.
UCLASS(ClassGroup=(Racing), meta=(BlueprintSpawnableComponent))
class RAGINGRACER_API UVehicleCombatComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    bool InitializeRace(const FString& VehicleId, double MaxHealth);
    bool SetInitialCapacity(double Capacity) { return HasAuthority() && bRaceInitialized && !bCombatEnabled && Life.SetInitialCapacity(Capacity); }
    void EndRace();
    bool EnableCombat();
    RagingRacer::EHealthChange ReceiveDamage(const RagingRacer::FDamageEvent& Event);
    double Repair(double Amount);
    void AdvanceRaceTime(double Seconds);
    const RagingRacer::FVehicleLifeState& GetLife() const { return Life; }
    FRacerDestroyed OnDestroyed;
    FRacerRespawnDue OnRespawnDue;
private:
    bool HasAuthority() const;
    UPROPERTY(Transient)
    TObjectPtr<UVehicleActionComponent> Actions;
    RagingRacer::FVehicleLifeState Life;
    bool bCombatEnabled = false;
    bool bRaceInitialized = false;
};
