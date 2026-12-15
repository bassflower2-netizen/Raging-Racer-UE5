#pragma once
#include "CoreMinimal.h"
#include "CombatDispatch.h"
#include "GameFramework/Actor.h"
#include "GreyboxHazard.generated.h"

class ARacerPawn;
class UStaticMeshComponent;

UCLASS()
class RAGINGRACER_API AGreyboxHazard : public AActor
{
    GENERATED_BODY()
public:
    AGreyboxHazard();
    void Initialize(ARacerPawn* Source, RagingRacer::EHazardProfile Profile);
    void Step(double Seconds, const TArray<ARacerPawn*>& Racers);
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Marker;
    TWeakObjectPtr<ARacerPawn> OwnerRacer;
    double Age = 0;
    double Damage = 25;
    bool bFreezing = false;
    bool bOil = false;
    bool bMagnetic = false;
    bool bElectronic = false;
    bool bAcidTrap = false;
    bool bGravityMine = false;
    bool bSporeTrap = false;
    bool bDriftNails = false;
    bool bAdhesionMine = false;
    bool bFireOilMine = false;
    double AcidRate = 0;
};
