#pragma once
#include "CoreMinimal.h"
#include "RearHazardRules.h"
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
    bool Initialize(ARacerPawn* Source, RagingRacer::EHazardProfile Profile);
    void Step(double Seconds, const TArray<ARacerPawn*>& Racers);
    bool PredictDamageThreatTo(const ARacerPawn* Target,RagingRacer::FDamageEvent& Event) const;
    bool BlocksRivalManeuver(const ARacerPawn* Racer,const FVector& A,const FVector& B,double TravelSeconds) const;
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
    RagingRacer::FRearHazardImpact Impact;
};
