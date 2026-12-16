#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GreyboxPickupLayout.h"
#include "GreyboxPickup.generated.h"
class UStaticMeshComponent;
class UStaticMesh;

UCLASS()
class RAGINGRACER_API AGreyboxPickup : public AActor
{
    GENERATED_BODY()
public:
    AGreyboxPickup();
    void Initialize(RagingRacer::EPickupKind Kind);
    RagingRacer::EPickupKind GetKind() const { return Type; }
    FGuid GetId() const { return Id; }
    bool IsAvailable() const { return !bClaimed; }
    void Consume();
    void UpdatePresentation(double Elapsed);
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Marker;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Accent;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> CubeMesh;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> CylinderMesh;
    double LastPresentation=-1.;
    RagingRacer::EPickupKind Type = RagingRacer::EPickupKind::Value;
    FGuid Id;
    bool bClaimed = false;
};
