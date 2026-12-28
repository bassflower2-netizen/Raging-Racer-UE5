#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RaceMotionBatch.h"
#include "RaceMapReplay.h"
#include "TimeTrialGhost.h"
#include "RaceLedger.h"
#include "RaceRewardNotice.h"
#include "PlayerHazardWarning.h"
#include "IncomingProjectile.h"
#include "RaceAnnouncementState.h"
#include "PrototypePickupVisual.h"
#include "CareerTransactions.h"
#include "GreyboxRivalBrain.h"
#include "DemoMenuState.h"
#include "CareerRaceSetup.h"
#include "CareerOverview.h"
#include "CareerAdvanceNotice.h"
#include "CareerGarageMenu.h"
#include "TrackRoadGeometry.h"
#include "DefinedEnvironmentZones.h"
#include "DefinedTrackObstacles.h"
#include "DriverSelection.h"
#include "GreyboxRaceMode.generated.h"

class ARacerPawn;
class AGreyboxTrack;
class AGreyboxPickup;
class AGreyboxHazard;

// Initial single-player development fixture, not a career race.
UCLASS()
class RAGINGRACER_API AGreyboxRaceMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AGreyboxRaceMode();
    virtual void Tick(float DeltaSeconds) override;
    bool IsDemoMenuOpen() const { return bDemoMenuOpen; }
    bool HasDemoMenu() const { return bUseDemoMenu; }
    bool HasSportRivals() const { return bUseDemoMenu && !bCareerFixture && DemoMenu.Sport(); }
    bool IsTimeTrial() const { return bUseDemoMenu && !bCareerFixture && DemoMenu.TimeTrial(); }
    const RagingRacer::FTimeTrialGhost& GetTrialGhost() const { return TrialGhost; }
    bool IsRacePaused() const { return bDemoMenuOpen && DemoMenu.bPause; }
    const RagingRacer::FDemoMenuState& GetDemoMenu() const { return DemoMenu; }
    const RagingRacer::FRaceDirectorState& GetRaceState() const { return Director; }
    const RagingRacer::FPlayerHazardWarning& GetPlayerHazardWarning() const { return PlayerHazardWarning; }
    const RagingRacer::FIncomingVolley& GetIncomingVolley() const { return IncomingVolley; }
    const RagingRacer::FRaceMapReplay& GetMapReplay() const { return MapReplay; }
    const RagingRacer::FMapReplayPlayback& GetReplayPlayer() const { return ReplayPlayer; }
    bool CanWatchReplay() const
    {
        return MapReplay.Ready() && Director.GetPhase()==RagingRacer::ERacePhase::Finished &&
            !bCareerSaveBlocked && !HasPendingCareerFinish() && FixtureStartError.IsEmpty();
    }
    FGuid GetPresentationRaceId() const { return RaceId; }
    TArray<FGuid> GetPresentationRacerIds() const
    {
        TArray<FGuid> Ids={PlayerId};
        Ids.Append(RivalIds);return Ids;
    }
    const RagingRacer::FRacerProgress* GetPlayerRaceProgress() const { return Director.Find(PlayerId); }
    const RagingRacer::FRaceLedger& GetDevelopmentLedger() const { return Ledger; }
    int64 GetTestCredits() const { return bCareerFixture ? CareerSession.GetCredits() : Ledger.GetCredits(); }
    RagingRacer::FRaceRewardSummary GetRaceRewardSummary() const
    {
        return bCareerFixture?CareerSession.GetRewardSummary():Ledger.GetSummary();
    }
    RagingRacer::FRewardNoticeReadout GetRewardNotice() const
    {
        return Director.GetPhase()==RagingRacer::ERacePhase::Running?
            RewardNotice.Read(Director.GetElapsed()):RagingRacer::FRewardNoticeReadout{};
    }
    const FString& GetFixtureStartError() const { return FixtureStartError; }
    const ARacerPawn* GetRivalAt(int32 Index) const;
    const AGreyboxPickup* GetPickupAt(int32 Index) const;
    int32 GetPickupSlotCount() const { return RacePickups.Num(); }
    bool GetPlayerPickupNotice(RagingRacer::EPickupKind& Out) const
    { return Director.GetPhase()==RagingRacer::ERacePhase::Running&&PickupNotice.Read(Director.GetElapsed(),Out); }
    int32 GetNextPlayerGate() const
    {
        const auto* P=Director.Find(PlayerId);
        return P && !P->Checkpoints.IsFinished()?P->Checkpoints.GetNextGate():INDEX_NONE;
    }
    const TArray<RagingRacer::FRaceGateGeometry>& GetRaceGates() const { return Gates; }
    const TArray<FVector>& GetTrackMapNodes() const { return ActiveTrackDefinition.GetNodes(); }
    const RagingRacer::FTrackDefinition& GetPresentationTrackDefinition() const { return ActiveTrackDefinition; }
    const RagingRacer::FTrackRoadPlan& GetTrackMapRoad() const { return ActiveRoadPlan; }
    bool HasDefinedTrackMap() const { return bDefinedPrototype; }
    bool IsCareerFixture() const { return bCareerFixture; }
    bool IsCareerSaveBlocked() const { return bCareerSaveBlocked; }
    bool HasPendingCareerFinish() const { return Career && Career->HasPendingFinish(); }
    FString GetNewlyUnlockedWorld() const
    { return RagingRacer::NewlyUnlockedWorld(QualifiedBeforeRace,GetQualifiedWorldCount(),!bCareerSaveBlocked && Career && Career->IsReady() && Director.GetPhase()==RagingRacer::ERacePhase::Finished); }
    // Only expose records from a confirmed, usable career profile.
    RagingRacer::FCareerTrackRecords GetSavedTrackRecords(const FString& World) const
    {
        return bCareerFixture && !bCareerSaveBlocked && Career && Career->IsReady()
            ? Career->GetProgress().GetTrackRecords(World) : RagingRacer::FCareerTrackRecords{};
    }
    int32 GetSplitLayoutRevision() const { return SplitLayoutRevision; }
    const RagingRacer::FCareerTrackRecords& GetTrackRecordsAtStart() const { return TrackRecordsAtStart; }
    int64 GetCareerPoints() const { return Career ? Career->GetProgress().GetPoints(ActiveWorld) : 0; }
    const FString& GetActiveWorld() const { return ActiveWorld; }
    const FString& GetSelectedWorld() const { return SelectedWorld; }
    bool IsCareerComplete() const { return bCareerFixture && !bCareerSaveBlocked && Career && Career->IsReady() && Career->GetProgress().IsCareerComplete(); }
    int32 GetQualifiedWorldCount() const { return Career && Career->IsReady() ? Career->GetProgress().GetQualifiedWorldCount() : 0; }
    bool IsTwelfthWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P12")); }
    bool OwnsTwelfthVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V12")); }
    int64 GetTwelfthVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P12"),TEXT("V12")) : 0; }
    bool IsEleventhWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P11")); }
    bool OwnsEleventhVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V11")); }
    int64 GetEleventhVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P11"),TEXT("V11")) : 0; }
    bool IsTenthWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P10")); }
    bool OwnsTenthVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V10")); }
    int64 GetTenthVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P10"),TEXT("V10")) : 0; }
    bool IsNinthWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P09")); }
    bool OwnsNinthVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V09")); }
    int64 GetNinthVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P09"),TEXT("V09")) : 0; }
    bool IsEighthWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P08")); }
    bool OwnsEighthVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V08")); }
    int64 GetEighthVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P08"),TEXT("V08")) : 0; }
    bool IsSeventhWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P07")); }
    bool OwnsSeventhVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V07")); }
    int64 GetSeventhVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P07"),TEXT("V07")) : 0; }
    bool IsSixthWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P06")); }
    bool OwnsSixthVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V06")); }
    int64 GetSixthVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P06"),TEXT("V06")) : 0; }
    bool IsFifthWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P05")); }
    bool OwnsFifthVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V05")); }
    int64 GetFifthVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P05"),TEXT("V05")) : 0; }
    bool IsFourthWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P04")); }
    bool OwnsFourthVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V04")); }
    int64 GetFourthVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P04"),TEXT("V04")) : 0; }
    bool IsThirdWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P03")); }
    bool IsNextWorldUnlocked() const { return Career && Career->GetProgress().IsUnlocked(TEXT("P02")); }
    int32 GetUpgradePrice(RagingRacer::EUpgradeCategory Category) const;
    bool HasUpgrade(RagingRacer::EUpgradeCategory Category) const;
    bool OwnsThirdVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V03")); }
    int64 GetThirdVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P03"),TEXT("V03")) : 0; }
    bool OwnsNextVehicle() const { return Career && Career->GetProgress().OwnsVehicle(TEXT("V02")); }
    int64 GetNextVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(TEXT("P02"),TEXT("V02")) : 0; }
    bool IsSelectingDriver() const { return bSelectingDriver; }
    bool IsSelectingCareerRace() const { return bSelectingCareerRace && !bPreRaceGarage && !bCareerOverview; }
    bool IsCareerOverview() const { return bCareerOverview; }
    bool IsCareerCombatOverview()const{return bCareerOverview&&CareerOverview.IsCombatPage();}
    RagingRacer::FCareerCombatRecords GetSavedCombatRecords(const FString& World)const
    {
        return bCareerFixture&&!bCareerSaveBlocked&&Career&&Career->IsReady()?
            Career->GetProgress().GetCombatRecords(World):RagingRacer::FCareerCombatRecords{};
    }
    RagingRacer::FCareerCombatTotals GetSavedCombatTotals()const
    {
        return bCareerFixture&&!bCareerSaveBlocked&&Career&&Career->IsReady()?
            Career->GetProgress().GetCombatTotals():RagingRacer::FCareerCombatTotals{};
    }
    RagingRacer::FCareerOverviewRow GetCareerOverviewRow(int32 Index) const
    {
        if(!Career||!Career->IsReady()||Index<0||Index>=12)return {};
        const FString W=FString::Printf(TEXT("P%02d"),Index+1);
        const FString V=FString::Printf(TEXT("V%02d"),Index+1);
        const auto& C=Career->GetProgress();
        return RagingRacer::MakeCareerOverviewRow(C.GetPoints(W),C.IsUnlocked(W),C.OwnsVehicle(V),C.GetUpgrades(V));
    }
    bool IsPreRaceGarage() const { return bPreRaceGarage; }
    const RagingRacer::FCareerGarageMenu& GetPreRaceGarage() const { return PreRaceGarage; }
    bool GarageVehicleOwned() const { return Career && Career->GetProgress().OwnsVehicle(PreRaceGarage.VehicleId()); }
    bool GarageVehicleUnlocked() const { return Career && Career->GetProgress().IsUnlocked(PreRaceGarage.HomeWorldId()); }
    int64 GarageVehiclePrice() const { return Career ? Career->GetProgress().GetOfferPrice(PreRaceGarage.HomeWorldId(),PreRaceGarage.VehicleId()) : 0; }
    int32 GarageUpgradeLevel(RagingRacer::EUpgradeCategory C) const { return Career ? Career->GetProgress().GetUpgrades(PreRaceGarage.VehicleId()).GetLevel(C) : 0; }
    RagingRacer::FVehicleUpgrades GetPresentationUpgrades(const FString& Vehicle)const
    {return Career&&Career->IsReady()&&Career->GetProgress().OwnsVehicle(Vehicle)?Career->GetProgress().GetUpgrades(Vehicle):RagingRacer::FVehicleUpgrades{};}
    RagingRacer::FUpgradePortfolio GetGarageUpgradePortfolio() const
    {
        return GarageVehicleOwned()?RagingRacer::SummarizeUpgrades(Career->GetProgress().GetUpgrades(PreRaceGarage.VehicleId())):RagingRacer::FUpgradePortfolio{};
    }
    int32 GarageUpgradePrice(RagingRacer::EUpgradeCategory C) const { return Career ? Career->GetProgress().GetUpgradePrice(CareerRaceSetup.WorldId(),PreRaceGarage.VehicleId(),C) : 0; }
    const RagingRacer::FCareerRaceSetup& GetCareerRaceSetup() const { return CareerRaceSetup; }
    int64 GetSetupWorldPoints() const { return Career ? Career->GetProgress().GetPoints(CareerRaceSetup.WorldId()) : 0; }
    const RagingRacer::FDriverSelection& GetDriverSelection() const { return DriverSelection; }
    const FString& GetSelectedDriver() const { return SelectedDriver; }
    const FString& GetSelectedVehicle() const { return SelectedVehicle; }
    int32 GetGarageSelection() const { return GarageSelection; }
    const FString& GetGarageFeedback() const { return GarageFeedback; }
    int64 GetCareerBalance() const { return Career ? Career->GetProgress().GetCredits() : 0; }
    int32 GetPlayerRank() const { return Director.GetRank(PlayerId); }
    int32 GetParticipantCount() const { return PlayerId.IsValid() ? Rivals.Num()+1 : 0; }
    int32 GetPlayerLap() const
    {
        const auto* P = Director.Find(PlayerId);
        return P ? FMath::Min(3,P->Checkpoints.GetCompletedLaps()+1) : 0;
    }
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(Transient) TObjectPtr<ARacerPawn> PlayerRacer;
    UPROPERTY(Transient) TObjectPtr<AGreyboxTrack> Track;
    UPROPERTY(Transient) TArray<TObjectPtr<ARacerPawn>> Rivals;
    TArray<FGuid> RivalIds;
    TArray<RagingRacer::FGreyboxRivalBrain> RivalBrains;
    TArray<TWeakObjectPtr<AGreyboxPickup>> RacePickups;
    TArray<TWeakObjectPtr<AGreyboxPickup>> RivalPickupTargets;
    RagingRacer::FGreyboxCourse ActiveCourse;
    RagingRacer::FTrackDefinition ActiveTrackDefinition;
    RagingRacer::FTrackRoadPlan ActiveRoadPlan;
    TArray<RagingRacer::FDefinedEnvironmentZone> ActiveZones;
    RagingRacer::FRaceDirectorState Director;
    RagingRacer::FTimeTrialGhost TrialGhost;
    RagingRacer::FRaceMapReplay MapReplay;
    RagingRacer::FMapReplayPlayback ReplayPlayer;
    void CaptureMapReplay();
    TArray<RagingRacer::FRaceGateGeometry> Gates;
    FGuid PlayerId;
    double Accumulator = 0;
    double AICombatElapsed = 0;
    RagingRacer::FRaceLedger Ledger;
    FGuid RaceId;
    bool StartFixture();
    bool CheckStartupSmoke();
    bool CheckFullRaceSmoke();
    RagingRacer::FArcadeDriveInput BuildAICommand(ARacerPawn* Rival,const FGuid& RacerId,
        const RagingRacer::FRacerProgress* Progress,RagingRacer::FGreyboxRivalBrain& Brain,
        TWeakObjectPtr<AGreyboxPickup>& CachedPickup,double RunningTime,
        const TArray<TWeakObjectPtr<AGreyboxHazard>>& StepHazards);
    bool bFullRaceSmoke=false;
    bool bFullRaceSmokeDone=false;
    double NextFullRaceReport=0;
    void LogFullRaceProgress() const;
    RagingRacer::FGreyboxRivalBrain SmokePlayerBrain;
    TWeakObjectPtr<AGreyboxPickup> SmokePlayerPickup;
    int32 LastAudibleCountdown=INDEX_NONE;
    RagingRacer::FRaceAnnouncementState RaceAnnouncements;
    RagingRacer::FPlayerHazardWarning PlayerHazardWarning;
    RagingRacer::FIncomingVolley IncomingVolley;
    RagingRacer::FPickupNotice PickupNotice;
    RagingRacer::FRaceRewardNotice RewardNotice;
    RagingRacer::FDemoMenuState DemoMenu;
    bool bUseDemoMenu=false;
    bool bDemoMenuOpen=false;
    bool bDemoReturnHeld=false;
    void PollDemoMenu(const APlayerController* PC);
    void LoadDemoSettings();
    void SaveDemoSettings() const;
    void ApplyDemoDisplaySettings() const;
    void ApplyDemoPawnSettings(ARacerPawn* Pawn) const;
    bool bStartupSmoke = false;
    bool bStartupSmokeDone = false;
    int32 SmokeCompletedCycles = 0;
    FGuid SmokePreviousRaceId;
    FGuid SmokePreviousPlayerId;
    TArray<FVector> SmokeGridPositions;
    bool ReportFixtureStartFailure(const TCHAR* Stage);
    FString FixtureStartError;
    bool bCareerFixture = false;
    bool bDefinedPrototype = false;
    FString DefinedWorld;
    TArray<RagingRacer::FDefinedTrackObstacle> ActiveObstacles;
    bool bSelectingDriver = false;
    RagingRacer::FDriverSelection DriverSelection;
    void PollDriverSelection(const APlayerController* PC);
    bool bSelectingCareerRace=false;
    bool bReturningFromDriver=false;
    int32 QualifiedBeforeRace=0;
    RagingRacer::FCareerTrackRecords TrackRecordsAtStart;
    int32 SplitLayoutRevision=0;
    RagingRacer::FCareerRaceSetup CareerRaceSetup;
    void PollCareerRaceSetup(const APlayerController* PC);
    bool bCareerOverview=false;
    RagingRacer::FCareerOverviewMenu CareerOverview;
    void PollCareerOverview(const APlayerController* PC);
    bool bPreRaceGarage=false;
    RagingRacer::FCareerGarageMenu PreRaceGarage;
    void PollPreRaceGarage(const APlayerController* PC);
    bool bCareerSaveBlocked = false;
    bool bFixtureClosed = false;
    double FinishCameraStartedAt=-1;
    TUniquePtr<RagingRacer::FCareerTransactions> Career;
    RagingRacer::FCareerRaceSession CareerSession;
    bool RecordPickup(const FGuid& PickupId);
    void ResetFixture();
    bool bRestartHeld = false;
    bool UpgradeHeld[4] = {};
    int32 GarageSelection = 0;
    FString ActiveWorld = TEXT("P01");
    FString SelectedWorld = TEXT("P01");
    FString BuiltWorld;
    FString SelectedVehicle = TEXT("V01");
    FString SelectedDriver = TEXT("D01");
    bool GarageUpHeld = false;
    bool GarageDownHeld = false;
    bool GarageConfirmHeld = false;
    void PurchaseGarageUpgrade(int32 Index);
    FString GarageFeedback;
    void PollGarage(const APlayerController* PC);
    bool SpawnPickups();
    bool AdvanceWithPickups(const TArray<RagingRacer::FRacerMotion>& Motions, double Seconds);
    int32 PickupSeed = 0;
    void HandleConfirmedKill(ARacerPawn* Source, ARacerPawn* Target, uint64 LifeId);
    void CloseFixture();
};
