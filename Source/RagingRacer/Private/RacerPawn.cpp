#include "RacerPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "UObject/ConstructorHelpers.h"
#include "VehicleActionComponent.h"
#include "VehicleActionInput.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "DrawDebugHelpers.h"
#include "GreyboxHazard.h"
#include "VehicleCombatComponent.h"

ARacerPawn::ARacerPawn()
{
    PrimaryActorTick.bCanEverTick = false;
    Hull = CreateDefaultSubobject<USphereComponent>(TEXT("Hull"));
    SetRootComponent(Hull);
    Hull->InitSphereRadius(110);
    Hull->SetCollisionProfileName(TEXT("Pawn"));
    Hull->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
    Hull->SetSimulatePhysics(false);
    Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    Body->SetupAttachment(Hull);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) Body->SetStaticMesh(Cube.Object);
    Body->SetRelativeScale3D(FVector(2.0,1.0,0.65));
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(Hull);
    Camera->SetAbsolute(false,true,false);
    Camera->SetRelativeLocation(FVector(0,0,1400));
    Camera->SetRelativeRotation(FRotator(-90,0,0));
    Camera->bUsePawnControlRotation = false;
    Actions = CreateDefaultSubobject<UVehicleActionComponent>(TEXT("Actions"));
    Combat = CreateDefaultSubobject<UVehicleCombatComponent>(TEXT("Combat"));
}

void ARacerPawn::ResetDrive()
{
    Drive.Reset(GetActorRotation().Yaw);
}

bool ARacerPawn::StepDrive(const RagingRacer::FArcadeDriveInput& Input, double Seconds,
    FVector& OutPrevious, FVector& OutCurrent, double& OutMotionFraction)
{
    auto EffectiveTuning = Tuning;
    if (Actions->GetEffects().HasEffect(RagingRacer::EEffectKind::Acceleration))
    {
        EffectiveTuning.Acceleration *= 1.5;
        EffectiveTuning.MaxSpeed *= 1.2;
    }
    if (!HasAuthority() || !bDriveEligible || !Drive.Step(Input,EffectiveTuning,Seconds)) return false;
    OutPrevious = GetActorLocation();
    SetActorRotation(FRotator(0,Drive.GetYaw(),0));
    FHitResult Hit;
    AddActorWorldOffset(Drive.GetVelocity()*Seconds,true,&Hit);
    OutCurrent = GetActorLocation();
    OutMotionFraction = Hit.bBlockingHit ? FMath::Clamp(double(Hit.Time),0.0,1.0) : 1.0;
    if (Hit.bBlockingHit) Drive.ResolveWall(Hit.Normal);
    return true;
}

RagingRacer::FArcadeDriveInput ARacerPawn::GetLocalDriveInput() const
{
    RagingRacer::FArcadeDriveInput Input;
    const auto* PC = Cast<APlayerController>(GetController());
    if (!PC || !PC->IsLocalController()) return Input;
    const double KeysThrottle = double(PC->IsInputKeyDown(EKeys::W)) - double(PC->IsInputKeyDown(EKeys::S));
    const double KeysSteer = double(PC->IsInputKeyDown(EKeys::D)) - double(PC->IsInputKeyDown(EKeys::A));
    const double PadThrottle = PC->GetInputAnalogKeyState(EKeys::Gamepad_RightTriggerAxis) -
        PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftTriggerAxis);
    const double PadSteer = PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftX);
    Input.Throttle = KeysThrottle != 0 ? KeysThrottle : (FMath::Abs(PadThrottle)>0.12 ? PadThrottle : 0);
    Input.Steering = KeysSteer != 0 ? KeysSteer : (FMath::Abs(PadSteer)>0.15 ? PadSteer : 0);
    Input.Brake = PC->IsInputKeyDown(EKeys::SpaceBar) ? 1.0 : 0.0;
    return Input;
}

bool ARacerPawn::InitializeCombat(const FString& VehicleId, double Health)
{
    if (!HasAuthority()) return false;
    Combat->OnDestroyed.RemoveAll(this);
    Combat->OnRespawnDue.RemoveAll(this);
    bDriveEligible = false;
    if (!Combat->InitializeRace(VehicleId,Health)) return false;
    ActiveVehicleId = VehicleId;
    Actions->OnActionActivated.RemoveAll(this);
    Actions->OnActionActivated.AddUObject(this,&ARacerPawn::HandleAction);
    Combat->OnDestroyed.AddUObject(this,&ARacerPawn::HandleDestroyed);
    Combat->OnRespawnDue.AddUObject(this,&ARacerPawn::HandleRespawn);
    Body->SetVisibility(true);
    Hull->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    ResetDrive();
    return true;
}

bool ARacerPawn::ActivateCombat()
{
    bDriveEligible = Combat->EnableCombat();
    return bDriveEligible;
}

void ARacerPawn::EndCombat()
{
    Combat->EndRace();
    bDriveEligible = false;
    ResetDrive();
}

bool ARacerPawn::IsDriveEligible() const { return bDriveEligible; }
void ARacerPawn::AdvanceCombat(double Seconds) { Combat->AdvanceRaceTime(Seconds); }

RagingRacer::EHealthChange ARacerPawn::ReceiveRaceDamage(const RagingRacer::FDamageEvent& Event)
{
    return Combat->ReceiveDamage(Event);
}

void ARacerPawn::HandleDestroyed(uint64 LifeId)
{
    bDriveEligible = false;
    ResetDrive();
    Body->SetVisibility(false);
    Hull->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ARacerPawn::HandleRespawn(const FTransform& Transform)
{
    SetActorTransform(Transform,false,nullptr,ETeleportType::TeleportPhysics);
    ResetDrive();
    Body->SetVisibility(true);
    // Exact-position return; temporary pawn overlap is tolerated by sweep logic.
    Hull->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    bDriveEligible = Combat->EnableCombat();
}

void ARacerPawn::HandleAction(RagingRacer::EActionSlot Slot, FName ActionId)
{
    if (Slot == RagingRacer::EActionSlot::Forward) FirePrototypeForward();
    // Supported self-effects are consumed directly by drive and damage resolution.
    UE_LOG(LogTemp, Verbose, TEXT("Racer action %s"), *ActionId.ToString());
}

bool ARacerPawn::RequestSelfAction(RagingRacer::EActionSlot Slot)
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible || ActiveVehicleId != TEXT("V01")) return false;
    // Do not spend charges on weapons or other chassis effects without a consumer.
    if (Slot != EActionSlot::Special && Slot != EActionSlot::Defense) return false;
    FEffectContext Context;
    return Actions->RequestAction(Slot,Context,true);
}

void ARacerPawn::PollLocalActions()
{
    using namespace RagingRacer;
    const auto* PC = Cast<APlayerController>(GetController());
    if (!PC || !PC->IsLocalController()) return;
    const FKey Keyboard[] = {EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four};
    const FKey Controller[] = {EKeys::Gamepad_FaceButton_Left,EKeys::Gamepad_FaceButton_Right,
        EKeys::Gamepad_FaceButton_Top,EKeys::Gamepad_FaceButton_Bottom};
    for (int32 I=0; I<4; ++I)
    {
        const bool Down = PC->IsInputKeyDown(Keyboard[I]) || PC->IsInputKeyDown(Controller[I]);
        if (Down && !PreviousButtons[I])
        {
            const auto Slot = ResolveActionKey(Keyboard[I]);
            if (Slot == EActionSlot::Forward) RequestForwardWeapon();
            else if (Slot == EActionSlot::Rear) RequestRearWeapon();
            else RequestSelfAction(Slot);
        }
        PreviousButtons[I] = Down;
    }
}

bool ARacerPawn::RequestForwardWeapon()
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible || ActiveVehicleId != TEXT("V01") || !GetWorld()) return false;
    return Actions->RequestAction(EActionSlot::Forward,FEffectContext{},true);
}

ARacerPawn* ARacerPawn::FindPrototypeTarget(bool bRear, FVector& OutEndpoint) const
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible || !GetWorld()) return nullptr;
    const FVector Start = GetActorLocation();
    const FVector End = Start + GetActorForwardVector()*(bRear ? -1000.0 : 1800.0);
    FCollisionQueryParams Query(SCENE_QUERY_STAT(PrototypeForward),false,this);
    FCollisionObjectQueryParams Objects;
    Objects.AddObjectTypesToQuery(ECC_WorldStatic);
    Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
    Objects.AddObjectTypesToQuery(ECC_Pawn);
    FHitResult Hit;
    const bool bHit = GetWorld()->LineTraceSingleByObjectType(Hit,Start,End,Objects,Query);
    OutEndpoint = bHit ? Hit.ImpactPoint : End;
    auto* Target = bHit ? Cast<ARacerPawn>(Hit.GetActor()) : nullptr;
    return IsValid(Target) && Target != this && Target->IsDriveEligible() ? Target : nullptr;
}

void ARacerPawn::FirePrototypeForward()
{
    using namespace RagingRacer;
    FVector Endpoint = GetActorLocation();
    auto* Target = FindPrototypeTarget(false,Endpoint);
    if (!GetWorld() || !bDriveEligible) return;
    const FVector Start = GetActorLocation();
    DrawDebugLine(GetWorld(),Start,Endpoint,FColor::Orange,false,0.12f,0,4);
    if (!Target) return;
    const FVector TowardSource = (Start-Target->GetActorLocation()).GetSafeNormal();
    const double Alignment = FVector::DotProduct(Target->GetActorForwardVector(),TowardSource);
    const auto Direction = TowardSource.IsNearlyZero() ? EHitDirection::Unknown :
        Alignment > 0.5 ? EHitDirection::Front : Alignment < -0.5 ? EHitDirection::Rear : EHitDirection::Side;
    Target->ReceiveRaceDamage({35,EDamageKind::Projectile,Direction});
}

void ARacerPawn::UpdatePrototypeAICombat()
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible || ActiveVehicleId != TEXT("V01")) return;
    FVector Endpoint;
    // Use identical resource and effect validation as player actions.
    if (FindPrototypeTarget(true,Endpoint))
    {
        if (Actions->GetState().CanActivate(EActionSlot::Defense)) RequestSelfAction(EActionSlot::Defense);
        if (Actions->GetState().CanActivate(EActionSlot::Rear)) RequestRearWeapon();
    }
    if (Actions->GetState().CanActivate(EActionSlot::Forward) && FindPrototypeTarget(false,Endpoint))
        RequestForwardWeapon();
}

bool ARacerPawn::RequestRearWeapon()
{
    using namespace RagingRacer;
    if (!HasAuthority() || !bDriveEligible || ActiveVehicleId != TEXT("V01") || !GetWorld() ||
        !Actions->GetState().CanActivate(EActionSlot::Rear)) return false;
    const FVector Position = GetActorLocation() - GetActorForwardVector()*240;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(RearHazard),false,this);
    FCollisionObjectQueryParams Objects;
    Objects.AddObjectTypesToQuery(ECC_WorldStatic);
    Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
    if (GetWorld()->OverlapAnyTestByObjectType(Position,FQuat::Identity,Objects,
        FCollisionShape::MakeSphere(60),Query)) return false;
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    auto* Hazard = GetWorld()->SpawnActor<AGreyboxHazard>(Position,FRotator::ZeroRotator,Params);
    if (!IsValid(Hazard)) return false;
    if (!Actions->RequestAction(EActionSlot::Rear,FEffectContext{},true))
    {
        Hazard->Destroy();
        return false;
    }
    Hazard->Initialize(this);
    return true;
}
