#pragma once
#include "CoreMinimal.h"
#include "CombatDispatch.h"
#include "PrototypeHazardVisual.h"
#include "GameFramework/Actor.h"
#include "GreyboxHazard.generated.h"

class ARacerPawn;
class UStaticMeshComponent;
class UStaticMesh;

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
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Accent;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> BoxMesh;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> SphereMesh;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> CylinderMesh;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> ConeMesh;
    RagingRacer::FHazardVisualProfile VisualProfile{};
    bool bAnimateVisual=false;
    double LastVisualAge=-1.;
    void UpdatePresentation();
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
