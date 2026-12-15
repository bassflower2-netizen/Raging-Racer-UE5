#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RaceMotionBatch.h"
#include "RaceLedger.h"
#include "GreyboxRivalBrain.h"
#include "GreyboxRaceMode.generated.h"

class ARacerPawn;
class AGreyboxTrack;

// Initial single-player development fixture, not a career race.
UCLASS()
class RAGINGRACER_API AGreyboxRaceMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AGreyboxRaceMode();
    virtual void Tick(float DeltaSeconds) override;
    const RagingRacer::FRaceDirectorState& GetRaceState() const { return Director; }
    int64 GetTestCredits() const { return Ledger.GetCredits(); }
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(Transient) TObjectPtr<ARacerPawn> PlayerRacer;
    UPROPERTY(Transient) TObjectPtr<AGreyboxTrack> Track;
    UPROPERTY(Transient) TArray<TObjectPtr<ARacerPawn>> Rivals;
    TArray<FGuid> RivalIds;
    TArray<RagingRacer::FGreyboxRivalBrain> RivalBrains;
    RagingRacer::FRaceDirectorState Director;
    TArray<RagingRacer::FRaceGateGeometry> Gates;
    FGuid PlayerId;
    double Accumulator = 0;
    double AICombatElapsed = 0;
    RagingRacer::FRaceLedger Ledger;
    FGuid RaceId;
    bool StartFixture();
    bool SpawnPickups();
    void ProcessPickups(const TArray<RagingRacer::FRacerMotion>& Motions);
    int32 PickupSeed = 0;
    void HandleConfirmedKill(ARacerPawn* Source, ARacerPawn* Target, uint64 LifeId);
    void CloseFixture();
};
