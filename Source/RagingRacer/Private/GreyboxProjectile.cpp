#include "GreyboxProjectile.h"
#include "RacerPawn.h"
#include "MireCombatRules.h"
#include "MagmaCombatRules.h"
#include "GaleCombatRules.h"
#include "AcidCombatRules.h"
#include "TitanCombatRules.h"
#include "CanyonCombatRules.h"
#include "ZeroGCombatRules.h"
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

void AGreyboxProjectile::Initialize(ARacerPawn* Source, ARacerPawn* Target, RagingRacer::EProjectileProfile Profile)
{
    using namespace RagingRacer;
    const bool bPlasma=Profile==EProjectileProfile::Mire;
    const bool bSalvo=Profile==EProjectileProfile::Salvo;
    const bool bRotary=Profile==EProjectileProfile::Rotary;
    const bool bRearNail=Profile==EProjectileProfile::RearNail;
    const bool bAcid=Profile==EProjectileProfile::Acid;
    const bool bHeavy=Profile==EProjectileProfile::Heavy;
    const bool bRapid=Profile==EProjectileProfile::Rapid;
    const bool bVacuum=Profile==EProjectileProfile::Vacuum;
    SourceRacer = Source;
    bPlasmaShot = bPlasma;
    bSalvoShot = bSalvo;
    bRotaryShot = bRotary;
    bNailShot = bRearNail;
    bAcidShot = bAcid;
    bHeavyShot = bHeavy;
    bRapidShot = bRapid;
    bVacuumShot = bVacuum;
    AcidRate = RagingRacer::AcidProjectileRate*(IsValid(Source)?Source->GetOffenseMultiplier():1.0);
    TargetRacer = (bPlasma || bSalvo || bRotary || bRearNail || bAcid || bRapid || bVacuum) ? nullptr : Target;
    const double Radius=bHeavy ? .6 : bRotary || bRearNail ? .24 : bPlasma ? .7 : .35;
    // Rockets and nails read as directional silhouettes. Plasma stays round.
    const bool bEnergy=bPlasma||bRotary||bVacuum||bAcid;
    Marker->SetRelativeScale3D(bEnergy?FVector(Radius):FVector(Radius*2.8,Radius*.8,Radius*.8));
    Age = 0;
    Damage = (bVacuum ? RagingRacer::VacuumPlasmaDamage : bRapid ? RagingRacer::RapidRocketDamage : bHeavy ? RagingRacer::TitanRocketDamage : bAcid ? RagingRacer::AcidImpactDamage : bRotary ? RagingRacer::GalePlasmaDamage : bRearNail ? RagingRacer::GaleNailDamage : bPlasma ? RagingRacer::FMirePlasmaProfile::Damage : bSalvo ? RagingRacer::MagmaRocketDamage : 35.0) * (IsValid(Source) ? Source->GetOffenseMultiplier() : 1.0);
}

void AGreyboxProjectile::Step(double Seconds)
{
    using namespace RagingRacer;
    if (!HasAuthority() || !GetWorld() || !FMath::IsFinite(Seconds) || Seconds <= 0 || Seconds > 0.05) return;
    const double Lifetime=bPlasmaShot ? FMirePlasmaProfile::Lifetime : 2.0;
    Seconds=FMath::Min(Seconds,Lifetime-Age);
    if (Seconds<=0) { Destroy(); return; }
    Age += Seconds;
    const FVector Start = GetActorLocation();
    if (auto* Target = TargetRacer.Get(); IsValid(Target) && Target->CanBeGuidedTarget())
    {
        const FVector Delta = Target->GetActorLocation()-Start;
        const double DesiredYaw = FMath::RadiansToDegrees(FMath::Atan2(Delta.Y,Delta.X));
        const double Yaw = GetActorRotation().Yaw;
        const double Error = FMath::FindDeltaAngleDegrees(Yaw,DesiredYaw);
        SetActorRotation(FRotator(0,Yaw+FMath::Clamp(Error,-180.0*Seconds,180.0*Seconds),0));
    }
    else TargetRacer.Reset();
    const FVector End = Start+GetActorForwardVector()*(bVacuumShot ? VacuumPlasmaSpeed : bRapidShot ? RapidRocketSpeed : bHeavyShot ? TitanRocketSpeed : bAcidShot ? 3200.0 : bRotaryShot ? GalePlasmaSpeed : bNailShot ? GaleNailSpeed : bPlasmaShot ? FMirePlasmaProfile::Speed : 4000.0)*Seconds;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(GreyboxProjectile),false,this);
    if (auto* Source = SourceRacer.Get()) Query.AddIgnoredActor(Source);
    FCollisionObjectQueryParams Objects;
    Objects.AddObjectTypesToQuery(ECC_WorldStatic);
    Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
    Objects.AddObjectTypesToQuery(ECC_Pawn);
    FHitResult Hit;
    if (GetWorld()->SweepSingleByObjectType(Hit,Start,End,FQuat::Identity,Objects,FCollisionShape::MakeSphere(bHeavyShot ? 30.0 : bRotaryShot ? GalePlasmaRadius : bNailShot ? 10.0 : bPlasmaShot ? FMirePlasmaProfile::Radius : 18.0),Query))
    {
        auto* Target = Cast<ARacerPawn>(Hit.GetActor());
        if (IsValid(Target) && Target->IsDriveEligible())
        {
            const double Alignment = FVector::DotProduct(Target->GetActorForwardVector(),-GetActorForwardVector());
            const auto Direction = Alignment > 0.5 ? EHitDirection::Front :
                Alignment < -0.5 ? EHitDirection::Rear : EHitDirection::Side;
            Target->ReceiveRaceDamage({Damage,bHeavyShot ? EDamageKind::Blast : bAcidShot ? EDamageKind::Corrosion : (bPlasmaShot || bRotaryShot || bVacuumShot) ? EDamageKind::Energy : EDamageKind::Projectile,Direction},SourceRacer.Get());
            if (bAcidShot && Target->IsDriveEligible()) Target->ApplyAcid(AcidDuration,AcidRate,SourceRacer.Get());
        }
        Destroy();
        return;
    }
    SetActorLocation(End);
    if (Age>=Lifetime) Destroy();
}
