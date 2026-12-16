#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ArcadeDriveState.h"
#include "PrototypeDriveVisual.h"
#include "PrototypeActionVisual.h"
#include "PrototypeGroundVisual.h"
#include "PrototypeCameraState.h"
#include "CombatCueState.h"
#include "CombatHUDReadout.h"
#include "RaceAudioSynthesis.h"
#include "PrototypeDrivingAudio.h"
#include "RaceAudioMix.h"
#include "LocalMusicPlaylist.h"
#include "DriverCatalog.h"
#include "WorldDriveTuning.h"
#include "GreyboxCourse.h"
#include "DefinedEnvironmentZones.h"
#include "CareerUpgrades.h"
#include "FreezeState.h"
#include "MireCombatRules.h"
#include "HydroCombatRules.h"
#include "GaleCombatRules.h"
#include "AcidCombatRules.h"
#include "TitanCombatRules.h"
#include "MyceliaRules.h"
#include "SporeCombatRules.h"
#include "RubiconRules.h"
#include "ZeroGCombatRules.h"
#include "VehicleCombatComponent.h"
#include "RacerPawn.generated.h"

class ARacerPawn;
DECLARE_MULTICAST_DELEGATE_ThreeParams(FConfirmedRacerKill, ARacerPawn*, ARacerPawn*, uint64);

class USphereComponent;
class UStaticMeshComponent;
class UStaticMesh;
class UCameraComponent;
class UAudioComponent;
class USoundWaveProcedural;
class UVehicleActionComponent;
class UVehicleCombatComponent;

// Greybox pawn. Simulation is explicitly stepped by the race coordinator.
UCLASS()
class RAGINGRACER_API ARacerPawn : public APawn
{
    GENERATED_BODY()
public:
    ARacerPawn();
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    bool StepDrive(const RagingRacer::FArcadeDriveInput& Input, double Seconds,
                   FVector& OutPrevious, FVector& OutCurrent, double& OutMotionFraction);
    void ResetDrive();
    void PlayLocalRaceSound(RagingRacer::ERaceSound Sound,double Strength=1.);
    void SetRaceAudioEnabled(bool bEnabled);
    void SetRaceAudioVolume(float Volume);
    void SetRaceAudioMix(const RagingRacer::FRaceAudioMix& Mix);
    void SetPrototypeCamera(bool bHeading);
    void SynchronizeLocalActionButtons();
    void TogglePrototypeCamera();
    void UpdateFinishCamera(double Age);
    void RestoreDrivingCamera();
    bool IsHeadingCamera() const { return bHeadingCamera; }
    double GetCameraImpactFeedback() const { return CameraFraming.GetImpact(); }
    bool IsRaceBodyVisible() const;
    void ApplyPrototypeLivery(int32 Slot);
    const RagingRacer::FCombatCueState& GetCombatCue() const { return CombatCue; }
    void SetEnvironmentTime(double Seconds) { if (FMath::IsFinite(Seconds) && Seconds>=0) EnvironmentTime=Seconds; }
    void SetDefinedIce(bool bIce){bDefinedIce=bIce;}
    void SetDefinedMud(bool bMud){bDefinedMud=bMud;}
    void ConfigureDefinedEnvironment(const RagingRacer::FTrackDefinition& Definition,
        const RagingRacer::FTrackRoadPlan& Road,const TArray<RagingRacer::FDefinedEnvironmentZone>& Zones);
    int32 GetWaterDepth() const;
    int32 GetLocalOrganicZone() const;
    bool IsLocalGravel() const;
    void ResolveAcidDamage(double Seconds);
    void ApplyEnvironmentalSpores();
    bool ApplySporeTrap(double Seconds);
    bool IsCloaked() const;
    bool ApplyMagneticAdhesion(double Seconds);
    bool IsMagneticallySlowed() const { return Adhesion.IsActive(); }
    bool IsReturningToDeck() const { return bRCSReturn && Jump.IsAirborne(); }
    bool IsJumping() const { return Jump.IsAirborne(); }
    bool IsSporeAffected() const { return Spores.IsActive(); }
    void ApplyEnvironmentalCorrosion(double Seconds);
    void ApplyEnvironmentalHeat(const RagingRacer::FGreyboxCourse& Course,double Seconds,
        bool bDefinedTrack=false,bool bInDefinedHeat=false);
    void ResolvePendingCollisionDamage();
    void DiscardPendingCollisionDamage();
    RagingRacer::FArcadeDriveTuning GetEffectiveDriveTuning() const;
    void ConsiderAISpecial(const RagingRacer::FArcadeDriveInput& Command, double ForwardClearance,
        bool bAllowAcceleration);
    void PollLocalActions();
    bool RequestForwardWeapon();
    bool RequestRearWeapon(bool* PlacementBlocked=nullptr);
    void UpdatePrototypeAICombat(bool bRecoveringRoute=false,bool bFinalLapChase=false);
    bool RequestSelfAction(RagingRacer::EActionSlot Slot);
    bool InitializeCombat(const FString& VehicleId, double Health, const FString& WorldId = TEXT("P01"));
    bool ActivateCombat();
    bool SetRaceDriver(const FString& DriverId);
    const FString& GetDriverId() const { return ActiveDriverId; }
    void SetRaceUpgrades(const RagingRacer::FVehicleUpgrades& Upgrades);
    double GetOffenseMultiplier() const;
    double GetMaxRaceHealth() const { return MaxRaceHealth; }
    void EndCombat();
    bool IsDriveEligible() const;
    void AdvanceCombat(double Seconds);
    const FString& GetVehicleId() const { return ActiveVehicleId; }
    double GetRaceHealth() const;
    int32 GetActionCharges(RagingRacer::EActionSlot Slot) const;
    double GetActionCooldown(RagingRacer::EActionSlot Slot) const;
    int32 GetActionCapacity(RagingRacer::EActionSlot Slot) const;
    double GetActionCooldownDuration(RagingRacer::EActionSlot Slot) const;
    double GetActionEffectRemaining(RagingRacer::EActionSlot Slot) const;
    const TCHAR* GetSelfActionContextHint(RagingRacer::EActionSlot Slot) const;
    RagingRacer::EActionAttemptNotice GetActionAttemptNotice(RagingRacer::EActionSlot Slot) const;
    bool ApplyFreeze(double Seconds);
    bool ApplyOilSlip(double Seconds);
    bool ApplyEMP(double Seconds);
    bool ApplyGravityImpairment(double Seconds);
    int32 GetUrbanZone() const;
    double GetLunarGravity() const;
    double GetLocalGravity() const;
    bool IsGravityImpaired() const { return GravityImpairment.IsActive(); }
    bool ApplyAcid(double Seconds,double Rate,ARacerPawn* Source);
    bool IsCorroding() const { return Acid.IsActive(); }
    bool CanBeGuidedTarget() const;
    bool IsEMPActive() const { return EMP.IsActive(); }
    bool IsFrozen() const { return Freeze.IsActive(); }
    bool ApplyRepairPickup();
    bool ApplyRechargePickup();
    RagingRacer::EHealthChange ReceiveRaceDamage(const RagingRacer::FDamageEvent& Event, ARacerPawn* Source = nullptr);
    FConfirmedRacerKill OnConfirmedKill;
private:
    void HandleDestroyed(uint64 LifeId);
    void HandleRespawn(const FTransform& Transform);
    RagingRacer::FCombatCueState CombatCue;
    RagingRacer::FActionAttemptNotices ActionAttempts;
    RagingRacer::FActionRejectAudioCadence ActionRejectAudio;
    bool bRaceAudioEnabled=true;
    float RaceAudioVolume=1.f;
    RagingRacer::FRaceAudioMix RaceAudioMix;
    RagingRacer::FDriveAudioLoad DriveAudioLoad;
    RagingRacer::FSurfaceAudioCadence SurfaceAudioCadence;
    void UpdateEngineAudio();
    void StopEngineAudio();
    void UpdateAmbientAudio();
    void StopAmbientAudio();
    void UpdateMusicAudio(double Seconds);
    void StopMusicTrack();
    void ResetMusicPlaylist();
    void PauseMusicAudio();
    bool StartNextMusicTrack(double Gain);
    void StopOneShotAudio();
    double GetRaceAudioGain(RagingRacer::EAudioChannel Channel) const;
    UAudioComponent* SpawnRaceAudio(USoundWaveProcedural* Wave,float Volume);
    bool CanPlayRaceAudio() const;
    UPROPERTY(Transient) TObjectPtr<UAudioComponent> EngineAudio;
    UPROPERTY(Transient) TObjectPtr<USoundWaveProcedural> EngineWave;
    TArray<int16> EnginePCM;
    UPROPERTY(Transient) TArray<TObjectPtr<UAudioComponent>> OneShotAudio;
    UPROPERTY(Transient) TObjectPtr<UAudioComponent> AmbientAudio;
    UPROPERTY(Transient) TObjectPtr<USoundWaveProcedural> AmbientWave;
    TArray<int16> AmbientPCM;
    bool bAmbientPrepared=false;
    UPROPERTY(Transient) TObjectPtr<UAudioComponent> MusicAudio;
    UPROPERTY(Transient) TObjectPtr<USoundWaveProcedural> MusicWave;
    TArray<FString> MusicFiles;
    TArray<uint8> MusicFileBytes;
    RagingRacer::FMusicWaveInfo MusicInfo;
    int32 MusicIndex=0,MusicQueued=0;
    bool bMusicScanned=false,bMusicPaused=false;
    double MusicDrainSeconds=0;
    bool bDriveEligible = false;
    bool bHeadingCamera = false;
    RagingRacer::FPrototypeCameraState CameraFraming;
    void UpdatePrototypeCamera(double Seconds,double Brake);
    bool bCameraButtonHeld = false;
    bool bPawnCollisionDeferred = false;
    void UpdateRespawnCollision();
    bool PreviousButtons[4] = {};
    FString ActiveVehicleId;
    FString ActiveDriverId;
    ARacerPawn* FindPrototypeTarget(bool bRear, FVector& OutEndpoint) const;
    void HandleAction(RagingRacer::EActionSlot Slot, FName ActionId);
    RagingRacer::FEffectContext BuildSelfActionContext() const;
public:
    RagingRacer::FArcadeDriveInput GetLocalDriveInput() const;
    virtual FVector GetVelocity() const override { return Drive.GetVelocity(); }
protected:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent> Hull;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Body;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> ChassisParts;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> ActionVisualParts;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> GroundVisualParts;
    UPROPERTY() TObjectPtr<UStaticMesh> ChassisBox;
    UPROPERTY() TObjectPtr<UStaticMesh> ChassisCylinder;
    UPROPERTY() TObjectPtr<UStaticMesh> ChassisSphere;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UVehicleActionComponent> Actions;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UVehicleCombatComponent> Combat;
private:
    RagingRacer::FPrototypeChassis ActiveChassisVisual;
    RagingRacer::FDriveVisualState DriveVisual;
    double DriveVisualAccumulator=0;
    void ApplyDriveVisualPose();
    RagingRacer::FGroundVisualState GroundVisual;
    FString GroundVisualWorld;
    double GroundVisualAccumulator=0;
    int32 CachedDamageVisualBand=INDEX_NONE;
    void UpdateDamageLivery(int32 Band);
    void ClearGroundVisuals();
    void UpdateGroundVisuals(const FVector& Previous,const FVector& Current,double Seconds,bool Braking);
    RagingRacer::FActionVisualState ActionVisual;
    RagingRacer::FActionVisualProfile ActionVisualProfiles[4];
    void ClearActionVisuals();
    void UpdateActionVisuals(double Seconds);
    void BeginActionVisual(RagingRacer::EActionSlot Slot);
    RagingRacer::FArcadeDriveState Drive;
    RagingRacer::FArcadeDriveTuning Tuning;
    RagingRacer::FWorldDriveProfile Surface;
    bool bDefinedIce=false;
    bool bDefinedMud=false;
    bool bDefinedEnvironment=false;
    RagingRacer::FTrackDefinition EnvironmentDefinition;
    RagingRacer::FTrackRoadPlan EnvironmentRoad;
    TArray<RagingRacer::FDefinedEnvironmentZone> EnvironmentZones;
    RagingRacer::FGreyboxCourse RaceCourse;
    RagingRacer::FVehicleUpgrades RaceUpgrades;
    double MaxRaceHealth = 100;
    double BaseRaceHealth = 100;
    RagingRacer::FFreezeState Freeze;
    RagingRacer::FOilSlipState OilSlip;
    RagingRacer::FEMPState EMP;
    RagingRacer::FDamageEvent PendingCollision;
    double CollisionCooldown = 0;
    RagingRacer::FArcadeJump Jump;
    RagingRacer::FAdhesionStatus Adhesion;
    bool bRCSReturn=false;
    bool bLunarLaunchUsed=false;
    double PendingLandingDamage=0;
    double EnvironmentTime = 0;
    RagingRacer::FGaleBurst GaleBurst;
    void SpawnGaleFollowup();
    RagingRacer::FAcidStatus Acid;
    RagingRacer::FSporeStatus Spores;
    RagingRacer::FGravityImpairment GravityImpairment;
    TWeakObjectPtr<ARacerPawn> AcidSource;
};
