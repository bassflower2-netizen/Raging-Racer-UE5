#include "GreyboxPickup.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AGreyboxPickup::AGreyboxPickup()
{
    PrimaryActorTick.bCanEverTick = false;
    Marker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Marker"));
    SetRootComponent(Marker);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Shape.Succeeded()) Marker->SetStaticMesh(Shape.Object);
    Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AGreyboxPickup::Initialize(RagingRacer::EPickupKind Kind)
{
    Type = Kind;
    Id = FGuid::NewGuid();
    using namespace RagingRacer;
    Marker->SetRelativeScale3D(Type == EPickupKind::Value ? FVector(0.7,0.7,0.7) :
        Type == EPickupKind::Repair ? FVector(1.0,0.4,0.4) : FVector(0.4,0.4,1.0));
}

void AGreyboxPickup::Consume()
{
    if (!HasAuthority() || bClaimed) return;
    bClaimed = true;
    Destroy();
}
