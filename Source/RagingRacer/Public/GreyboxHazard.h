#pragma once
#include "CoreMinimal.h"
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
    void Initialize(ARacerPawn* Source, bool bFreezeMine = false, bool bOilPatch = false, bool bProximity = false, bool bEMP = false, bool bAcid = false, bool bGravity = false, bool bSpore = false, bool bDrift = false, bool bAdhesion = false, bool bFireOil = false);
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
