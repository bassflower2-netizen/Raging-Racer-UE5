#include "GreyboxTrack.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PointLightComponent.h"
#include "UObject/ConstructorHelpers.h"

AGreyboxTrack::AGreyboxTrack()
{
    PrimaryActorTick.bCanEverTick = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
    auto* Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("FixtureSun"));
    Sun->SetupAttachment(GetRootComponent());
    Sun->SetMobility(EComponentMobility::Movable);
    Sun->SetRelativeRotation(FRotator(-60,-35,0));
    Sun->SetIntensity(4.0f);
    for (int32 I=0; I<4; ++I)
    {
        const FName Name(*FString::Printf(TEXT("Fill%d"),I));
        auto* Fill = CreateDefaultSubobject<UPointLightComponent>(Name);
        Fill->SetupAttachment(GetRootComponent());
        Fill->SetMobility(EComponentMobility::Movable);
        Fill->SetRelativeLocation(FVector(I<2 ? 0 : 5000,I%2 ? 5000 : 0,900));
        Fill->SetAttenuationRadius(4000);
        Fill->SetIntensity(4000);
    }
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Shape.Succeeded()) Cube = Shape.Object;
}

bool AGreyboxTrack::AddPiece(const FVector& Center, const FVector& Size, bool bBlocking)
{
    if (!Cube) return false;
    auto* Piece = NewObject<UStaticMeshComponent>(this);
    if (!Piece) return false;
    AddInstanceComponent(Piece);
    Piece->SetupAttachment(GetRootComponent());
    Piece->SetMobility(EComponentMobility::Movable);
    Piece->SetStaticMesh(Cube);
    Piece->SetRelativeLocation(Center);
    Piece->SetRelativeScale3D(Size / 100.0);
    Piece->SetCollisionProfileName(bBlocking ? TEXT("BlockAll") : TEXT("NoCollision"));
    Piece->SetGenerateOverlapEvents(false);
    Piece->RegisterComponent();
    Pieces.Add(Piece);
    return Piece->IsRegistered();
}

bool AGreyboxTrack::Build()
{
    if (!HasAuthority() || !Cube || !Pieces.IsEmpty()) return false;
    // Square ring: centerline x/y 0 and 5000; drive corridor +/- 650 cm.
    // Floor top at zero, pawn center at 120 cm.
    bool Ok = AddPiece(FVector(2500,2500,-25), FVector(6500,6500,50), true);
    // Outer boundary, then central island. Each wall reaches 300 cm high.
    Ok &= AddPiece(FVector(2500,-700,150), FVector(6500,100,300), true);
    Ok &= AddPiece(FVector(2500,5700,150), FVector(6500,100,300), true);
    Ok &= AddPiece(FVector(-700,2500,150), FVector(100,6500,300), true);
    Ok &= AddPiece(FVector(5700,2500,150), FVector(100,6500,300), true);
    Ok &= AddPiece(FVector(2500,2500,150), FVector(3700,3700,300), true);
    // Low nonblocking checkpoint markers, shifted onto straight sections.
    Ok &= AddPiece(FVector(2000,0,2), FVector(30,1200,4), false);
    Ok &= AddPiece(FVector(5000,2000,2), FVector(1200,30,4), false);
    Ok &= AddPiece(FVector(3000,5000,2), FVector(30,1200,4), false);
    Ok &= AddPiece(FVector(0,3000,2), FVector(1200,30,4), false);
    return Ok;
}
