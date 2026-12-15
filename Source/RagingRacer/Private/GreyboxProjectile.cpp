#include "GreyboxProjectile.h"
#include "RacerPawn.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "UObject/ConstructorHelpers.h"

AGreyboxProjectile::AGreyboxProjectile()
{
    PrimaryActorTick.bCanEverTick = false;
    Marker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Marker"));
    SetRootComponent(Marker);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (Shape.Succeeded()) Marker->SetStaticMesh(Shape.Object);
    Marker->SetRelativeScale3D(FVector(0.35));
    Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AGreyboxProjectile::Initialize(ARacerPawn* Source, ARacerPawn* Target)
{
    SourceRacer = Source;
    TargetRacer = Target;
    Age = 0;
    Damage = 35 * (IsValid(Source) ? Source->GetOffenseMultiplier() : 1.0);
}

void AGreyboxProjectile::Step(double Seconds)
{
    using namespace RagingRacer;
    if (!HasAuthority() || !GetWorld() || !FMath::IsFinite(Seconds) || Seconds <= 0 || Seconds > 0.05) return;
    Age += Seconds;
    if (Age >= 2.0) { Destroy(); return; }
    const FVector Start = GetActorLocation();
    if (auto* Target = TargetRacer.Get(); IsValid(Target) && Target->IsDriveEligible())
    {
        const FVector Delta = Target->GetActorLocation()-Start;
        const double DesiredYaw = FMath::RadiansToDegrees(FMath::Atan2(Delta.Y,Delta.X));
        const double Yaw = GetActorRotation().Yaw;
        const double Error = FMath::FindDeltaAngleDegrees(Yaw,DesiredYaw);
        SetActorRotation(FRotator(0,Yaw+FMath::Clamp(Error,-180.0*Seconds,180.0*Seconds),0));
    }
    else TargetRacer.Reset();
    const FVector End = Start+GetActorForwardVector()*4000*Seconds;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(GreyboxProjectile),false,this);
    if (auto* Source = SourceRacer.Get()) Query.AddIgnoredActor(Source);
    FCollisionObjectQueryParams Objects;
    Objects.AddObjectTypesToQuery(ECC_WorldStatic);
    Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
    Objects.AddObjectTypesToQuery(ECC_Pawn);
    FHitResult Hit;
    if (GetWorld()->SweepSingleByObjectType(Hit,Start,End,FQuat::Identity,Objects,FCollisionShape::MakeSphere(18),Query))
    {
        auto* Target = Cast<ARacerPawn>(Hit.GetActor());
        if (IsValid(Target) && Target->IsDriveEligible())
        {
            const double Alignment = FVector::DotProduct(Target->GetActorForwardVector(),-GetActorForwardVector());
            const auto Direction = Alignment > 0.5 ? EHitDirection::Front :
                Alignment < -0.5 ? EHitDirection::Rear : EHitDirection::Side;
            Target->ReceiveRaceDamage({Damage,EDamageKind::Projectile,Direction},SourceRacer.Get());
        }
        Destroy();
        return;
    }
    SetActorLocation(End);
}
