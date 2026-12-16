#include "GreyboxPickup.h"
#include "PrototypePickupVisual.h"
#include "PrototypeVisualPalette.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AGreyboxPickup::AGreyboxPickup()
{
    PrimaryActorTick.bCanEverTick = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
    Marker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Marker"));
    Accent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Accent"));
    Marker->SetupAttachment(GetRootComponent());
    Accent->SetupAttachment(GetRootComponent());
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if(Cube.Succeeded())CubeMesh=Cube.Object;
    if(Cylinder.Succeeded())CylinderMesh=Cylinder.Object;
    Marker->SetStaticMesh(CubeMesh.Get());
    Accent->SetStaticMesh(CubeMesh.Get());
    for(auto* Part:{Marker.Get(),Accent.Get()})
    {
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetGenerateOverlapEvents(false);
        Part->SetCanEverAffectNavigation(false);
    }
    Accent->SetVisibility(false);
}

void AGreyboxPickup::Initialize(RagingRacer::EPickupKind Kind)
{
    Type = Kind;
    Id = FGuid::NewGuid();
    using namespace RagingRacer;
    Marker->SetStaticMesh(Type==EPickupKind::Value&&CylinderMesh?CylinderMesh.Get():CubeMesh.Get());
    Accent->SetVisibility(true);
    const auto Color=PickupVisualColor(Type);
    const FLinearColor Tint(float(Color.X),float(Color.Y),float(Color.Z));
    TintPrototypeMesh(Marker.Get(),0,Tint);
    TintPrototypeMesh(Accent.Get(),0,Type==EPickupKind::Value?FLinearColor(.98f,.90f,.48f):Tint);
    LastPresentation=-1.;
    UpdatePresentation(0.);
}

void AGreyboxPickup::UpdatePresentation(double Elapsed)
{
    using namespace RagingRacer;
    if(bClaimed||!FMath::IsFinite(Elapsed)||Elapsed<0||
        (LastPresentation>=0&&Elapsed-LastPresentation<.05))return;
    FPickupVisualPose Pose;
    if(!SamplePickupVisual(Type,Elapsed,Pose))return;
    LastPresentation=Elapsed;
    Marker->SetRelativeLocation(Pose.MarkerPosition);
    Accent->SetRelativeLocation(Pose.AccentPosition);
    Marker->SetRelativeRotation(FRotator(0,Pose.Yaw,0));
    Accent->SetRelativeRotation(FRotator(0,Pose.Yaw,0));
    Marker->SetRelativeScale3D(Pose.MarkerScale);
    Accent->SetRelativeScale3D(Pose.AccentScale);
}

void AGreyboxPickup::Consume()
{
    if (!HasAuthority() || bClaimed) return;
    bClaimed = true;
    Destroy();
}
