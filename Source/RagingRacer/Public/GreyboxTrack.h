#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GreyboxCourse.h"
#include "DefinedEnvironmentZones.h"
#include "GreyboxTrack.generated.h"

class UStaticMesh;
class UProceduralMeshComponent;
class UStaticMeshComponent;
class UExponentialHeightFogComponent;

UCLASS()
class RAGINGRACER_API AGreyboxTrack : public AActor
{
    GENERATED_BODY()
public:
    AGreyboxTrack();
    bool BuildDefinedRoad(const RagingRacer::FTrackDefinition& Definition,const TArray<RagingRacer::FDefinedEnvironmentZone>& Zones = {},const FString& World=TEXT("P01"));
    bool Build(const RagingRacer::FGreyboxCourse& Course = {});
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UExponentialHeightFogComponent> WorldFog;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> Cube;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> ScenerySphere;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> SceneryCone;
    UPROPERTY(Transient) TObjectPtr<UProceduralMeshComponent> DefinedRoad;
    UPROPERTY(Transient) TArray<TObjectPtr<UStaticMeshComponent>> Pieces;
    bool AddPiece(const FVector& Center, const FVector& Size, bool bBlocking,double Yaw=0);
};
