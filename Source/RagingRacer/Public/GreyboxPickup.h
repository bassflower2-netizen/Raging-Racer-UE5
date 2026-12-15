#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GreyboxPickupLayout.h"
#include "GreyboxPickup.generated.h"
class UStaticMeshComponent;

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
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Marker;
    RagingRacer::EPickupKind Type = RagingRacer::EPickupKind::Value;
    FGuid Id;
    bool bClaimed = false;
};
