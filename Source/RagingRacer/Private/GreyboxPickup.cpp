#include "GreyboxPickup.h"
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
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if(Cube.Succeeded())CubeMesh=Cube.Object;
    if(Sphere.Succeeded())SphereMesh=Sphere.Object;
    Marker->SetStaticMesh(CubeMesh.Get());
    Accent->SetStaticMesh(CubeMesh.Get());
    for(auto* Part:{Marker.Get(),Accent.Get()})
    {
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetGenerateOverlapEvents(false);
    }
    Accent->SetVisibility(false);
}

void AGreyboxPickup::Initialize(RagingRacer::EPickupKind Kind)
{
    Type = Kind;
    Id = FGuid::NewGuid();
    using namespace RagingRacer;
    Marker->SetStaticMesh(Type==EPickupKind::Value && SphereMesh?SphereMesh.Get():CubeMesh.Get());
    Marker->SetRelativeLocation(FVector::ZeroVector);
    Accent->SetRelativeLocation(FVector::ZeroVector);
    Accent->SetVisibility(Type!=EPickupKind::Value);
    const FLinearColor Tint=Type==EPickupKind::Repair?FLinearColor(.05,.85,.18):
        Type==EPickupKind::Recharge?FLinearColor(.05,.4,1):FLinearColor(1,.65,.025);
    TintPrototypeMesh(Marker.Get(),0,Tint);
    TintPrototypeMesh(Accent.Get(),0,Tint);
    switch(Type)
    {
        case EPickupKind::Value:
            Marker->SetRelativeScale3D(FVector(.85,.85,.85));
            break;
        case EPickupKind::Repair:
            Marker->SetRelativeScale3D(FVector(1.2,.38,.35));
            Accent->SetRelativeScale3D(FVector(.38,1.2,.35));
            break;
        case EPickupKind::Recharge:
            // Two ammunition blocks, distinguishable from the repair cross.
            Marker->SetRelativeScale3D(FVector(.9,.35,.55));
            Marker->SetRelativeLocation(FVector(0,-29,0));
            Accent->SetRelativeScale3D(FVector(.9,.35,.55));
            Accent->SetRelativeLocation(FVector(0,29,0));
            break;
    }
}

void AGreyboxPickup::Consume()
{
    if (!HasAuthority() || bClaimed) return;
    bClaimed = true;
    Destroy();
}
