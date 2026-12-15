#include "RacerPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "UObject/ConstructorHelpers.h"
#include "VehicleActionComponent.h"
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
    if (!HasAuthority() || !Drive.Step(Input,Tuning,Seconds)) return false;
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
