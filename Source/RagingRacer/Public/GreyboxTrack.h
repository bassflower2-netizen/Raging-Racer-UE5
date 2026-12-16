#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GreyboxCourse.h"
#include "DefinedEnvironmentZones.h"
#include "PrototypeWeather.h"
#include "PrototypeWorldLighting.h"
#include "PrototypeSceneryMotion.h"
#include "PrototypeTrackGuidance.h"
#include "GreyboxTrack.generated.h"

class UStaticMesh;
class UProceduralMeshComponent;
class UStaticMeshComponent;
class UInstancedStaticMeshComponent;
class UExponentialHeightFogComponent;
class UPointLightComponent;

UCLASS()
class RAGINGRACER_API AGreyboxTrack : public AActor
{
    GENERATED_BODY()
public:
    AGreyboxTrack();
    bool BuildDefinedRoad(const RagingRacer::FTrackDefinition& Definition,const TArray<RagingRacer::FDefinedEnvironmentZone>& Zones = {},const FString& World=TEXT("P01"));
    bool Build(const RagingRacer::FGreyboxCourse& Course = {});
    void UpdatePrototypeWeather(double Seconds,const FVector& Focus);
    void UpdateStartZoneLighting(const RagingRacer::FRaceDirectorState& Race);
    void UpdateCheckpointHighlight(const RagingRacer::FRaceDirectorState& Race,const FGuid& Player);
private:
    UPROPERTY(Transient) TObjectPtr<UInstancedStaticMeshComponent> WeatherMesh;
    RagingRacer::FWeatherProfile WeatherProfile{};
    double WeatherTime=0,WeatherAccumulator=0;
    UPROPERTY(Transient) TArray<TObjectPtr<UPointLightComponent>> AnimatedFills;
    UPROPERTY(Transient) TArray<TObjectPtr<UPointLightComponent>> StartZoneLights;
    RagingRacer::EStartZoneLight LastStartZoneLight=RagingRacer::EStartZoneLight::Off;
    UPROPERTY(Transient) TObjectPtr<UInstancedStaticMeshComponent> CheckpointHighlight;
    TArray<RagingRacer::FGateAccent> HighlightAccents;
    int32 HighlightGateCount=0,LastHighlightedGate=INDEX_NONE;
    RagingRacer::FWorldLightProfile ActiveWorldLight{};
    RagingRacer::FWorldLightAccent ActiveLightAccent{};
    double LightTime=0,LightAccumulator=0;
    UPROPERTY(Transient) TArray<TObjectPtr<UInstancedStaticMeshComponent>> AnimatedSceneryMeshes;
    TArray<int32> AnimatedSceneryIndices;
    TArray<RagingRacer::FSceneryMotion> AnimatedSceneryMotions;
    double SceneryTime=0,SceneryAccumulator=0;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UExponentialHeightFogComponent> WorldFog;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> Cube;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> ScenerySphere;
    UPROPERTY(Transient) TObjectPtr<UStaticMesh> SceneryCone;
    UPROPERTY(Transient) TObjectPtr<UProceduralMeshComponent> DefinedRoad;
    UPROPERTY(Transient) TArray<TObjectPtr<UStaticMeshComponent>> Pieces;
    bool AddPiece(const FVector& Center, const FVector& Size, bool bBlocking,double Yaw=0);
};
