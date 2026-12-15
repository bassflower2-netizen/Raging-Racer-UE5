#include "GreyboxHazard.h"
#include "RacerPawn.h"
#include "MagmaCombatRules.h"
#include "HydroCombatRules.h"
#include "AcidCombatRules.h"
#include "TitanCombatRules.h"
#include "SporeCombatRules.h"
#include "CanyonCombatRules.h"
#include "ZeroGCombatRules.h"
#include "NeonCombatRules.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AGreyboxHazard::AGreyboxHazard()
{
    PrimaryActorTick.bCanEverTick = false;
    Marker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Marker"));
    SetRootComponent(Marker);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) Marker->SetStaticMesh(Cube.Object);
    Marker->SetRelativeScale3D(FVector(1.2,1.2,0.12));
    Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AGreyboxHazard::Initialize(ARacerPawn* Source, RagingRacer::EHazardProfile Profile)
{
    using namespace RagingRacer;
    const bool bFreezeMine=Profile==EHazardProfile::Freeze;
    const bool bOilPatch=Profile==EHazardProfile::Oil;
    const bool bProximity=Profile==EHazardProfile::Proximity;
    const bool bEMP=Profile==EHazardProfile::EMP;
    const bool bAcid=Profile==EHazardProfile::Acid;
    const bool bGravity=Profile==EHazardProfile::Gravity;
    const bool bSpore=Profile==EHazardProfile::Spore;
    const bool bDrift=Profile==EHazardProfile::Drift;
    const bool bAdhesion=Profile==EHazardProfile::Adhesion;
    const bool bFireOil=Profile==EHazardProfile::FireOil;
    OwnerRacer = Source;
    Age = 0;
    bElectronic = bEMP;
    bAcidTrap = bAcid;
    bGravityMine = bGravity;
    bSporeTrap = bSpore;
    bDriftNails = bDrift;
    bAdhesionMine = bAdhesion;
    bFireOilMine = bFireOil;
    if (bFireOilMine) Marker->SetRelativeScale3D(FVector(2.5,2.5,0.18));
    if (bAdhesionMine) Marker->SetRelativeScale3D(FVector(1.6,1.6,0.35));
    if (bDriftNails) Marker->SetRelativeScale3D(FVector(2.1,2.1,0.10));
    if (bSporeTrap) Marker->SetRelativeScale3D(FVector(2.6,2.6,0.2));
    if (bGravityMine) Marker->SetRelativeScale3D(FVector(1.4,1.4,0.5));
    AcidRate = RagingRacer::AcidTrapRate*(IsValid(Source)?Source->GetOffenseMultiplier():1.0);
    if (bAcidTrap) Marker->SetRelativeScale3D(FVector(2,2,0.08));
    bMagnetic = bProximity;
    if (bElectronic) Marker->SetRelativeScale3D(FVector(1.0,1.0,0.25));
    bOil = bOilPatch;
    if (bMagnetic) Marker->SetRelativeScale3D(FVector(1.0,1.0,0.5));
    bFreezing = bFreezeMine && !bOil;
    if (bOil) Marker->SetRelativeScale3D(FVector(2.2,2.2,0.06));
    if (bFreezing) Marker->SetRelativeScale3D(FVector(0.9,0.9,0.6));
    Damage = ((bFreezing || bOil || bElectronic || bAcidTrap || bSporeTrap) ? 0.0 : bFireOilMine ? RagingRacer::FireOilDamage : bAdhesionMine ? RagingRacer::MagneticAdhesionDamage : bDriftNails ? RagingRacer::DriftNailDamage : bGravityMine ? RagingRacer::TitanMineDamage : bMagnetic ? RagingRacer::MagmaMineDamage : 25.0) * (IsValid(Source) ? Source->GetOffenseMultiplier() : 1.0);
}

void AGreyboxHazard::Step(double Seconds, const TArray<ARacerPawn*>& Racers)
{
    using namespace RagingRacer;
    if (!HasAuthority() || !FMath::IsFinite(Seconds) || Seconds <= 0) return;
    Age += Seconds;
    if (Age >= 12) { Destroy(); return; }
    if (Age < 0.25) return;
    for (auto* Racer : Racers)
    {
        if (!IsValid(Racer) || Racer == OwnerRacer.Get() || !Racer->IsDriveEligible()) continue;
        const FVector Delta = GetActorLocation() - Racer->GetActorLocation();
        if (FMath::Abs(Delta.Z) > 160 || Delta.SizeSquared2D() > FMath::Square(bFireOilMine ? FireOilRadius : bAdhesionMine ? 250.0 : bDriftNails ? DriftNailRadius : bSporeTrap ? SporeTrapRadius : bGravityMine ? 280.0 : bMagnetic ? MagmaMineRadius : bElectronic ? 240.0 : (bOil || bAcidTrap) ? 220.0 : 170.0)) continue;
        const double Alignment = FVector::DotProduct(Racer->GetActorForwardVector(),Delta.GetSafeNormal2D());
        const auto Direction = Delta.IsNearlyZero() ? EHitDirection::Unknown :
            Alignment > 0.5 ? EHitDirection::Front : Alignment < -0.5 ? EHitDirection::Rear : EHitDirection::Side;
        {
            // Every trap must respect blocking track geometry.
            FCollisionQueryParams Query(SCENE_QUERY_STAT(MagneticMine),false,this);
            FCollisionObjectQueryParams Objects;
            Objects.AddObjectTypesToQuery(ECC_WorldStatic);
            Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
            FHitResult Hit;
            if (!GetWorld() || GetWorld()->LineTraceSingleByObjectType(Hit,GetActorLocation(),Racer->GetActorLocation(),Objects,Query)) continue;
        }
        if (bMagnetic || bElectronic || bGravityMine || bAdhesionMine)
        {
            if (bElectronic) Racer->ApplyEMP(EMPDuration);
            else
            {
                Racer->ReceiveRaceDamage({Damage,EDamageKind::Blast,Direction},OwnerRacer.Get());
                if (bGravityMine && Racer->IsDriveEligible()) Racer->ApplyGravityImpairment(TitanMineDuration);
                if (bAdhesionMine && Racer->IsDriveEligible()) Racer->ApplyMagneticAdhesion(MagneticAdhesionDuration);
            }
        }
        else if (bFireOilMine)
        {
            Racer->ReceiveRaceDamage({Damage,EDamageKind::Heat,Direction},OwnerRacer.Get());
            if (Racer->IsDriveEligible()) Racer->ApplyOilSlip(FireOilDuration);
        }
        else if (bDriftNails)
        {
            Racer->ReceiveRaceDamage({Damage,EDamageKind::Obstacle,Direction},OwnerRacer.Get());
            if (Racer->IsDriveEligible()) Racer->ApplyOilSlip(DriftNailDuration);
        }
        else if (bSporeTrap) Racer->ApplySporeTrap(SporeTrapDuration);
        else if (bAcidTrap) Racer->ApplyAcid(AcidDuration,AcidRate,OwnerRacer.Get());
        else if (bOil) Racer->ApplyOilSlip(2.5);
        else if (bFreezing) Racer->ApplyFreeze(2.0);
        else Racer->ReceiveRaceDamage({Damage,EDamageKind::Obstacle,Direction},OwnerRacer.Get());
        Destroy();
        return;
    }
}
