#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GreyboxTrack.generated.h"

class UStaticMesh;
class UStaticMeshComponent;

UCLASS()
class RAGINGRACER_API AGreyboxTrack : public AActor
{
    GENERATED_BODY()
public:
    AGreyboxTrack();
    bool Build();
private:
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> Cube;
    UPROPERTY(Transient) TArray<TObjectPtr<UStaticMeshComponent>> Pieces;
    bool AddPiece(const FVector& Center, const FVector& Size, bool bBlocking);
};
