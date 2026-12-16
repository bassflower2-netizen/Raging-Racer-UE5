#include "GreyboxProjectile.h"
#include "PrototypeVisualPalette.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "PrototypeCombatGeometry.h"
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
    Marker->SetGenerateOverlapEvents(false);
    Marker->SetCanEverAffectNavigation(false);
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
    BaseMarkerScale=bEnergy?FVector(Radius):FVector(Radius*2.8,Radius*.8,Radius*.8);
    Marker->SetRelativeScale3D(BaseMarkerScale);
    Age = 0;
    bTrailEnabled=GetNetMode()!=NM_DedicatedServer &&
        !FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke")) &&
        !FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke")) &&
        ResolveProjectileVisual(Profile,VisualProfile);
    if(bTrailEnabled)
    {
        const auto& C=VisualProfile.Color;
        const FLinearColor Tint(float(C.X),float(C.Y),float(C.Z));
        TintPrototypeMesh(Marker.Get(),0,Tint);
        Trail.Reset(GetActorLocation());
        for(int32 I=0;I<ProjectileTrailSegments;++I)
        {
            auto* Mesh=NewObject<UStaticMeshComponent>(this);
            if(!IsValid(Mesh))break;
            AddInstanceComponent(Mesh);
            Mesh->SetupAttachment(Marker);
            Mesh->SetAbsolute(true,true,true);
            Mesh->SetStaticMesh(Marker->GetStaticMesh());
            Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Mesh->SetGenerateOverlapEvents(false);
            Mesh->SetCanEverAffectNavigation(false);
            Mesh->SetCastShadow(false);
            Mesh->SetVisibility(false);
            Mesh->RegisterComponent();
            TintPrototypeMesh(Mesh,0,Tint);
            TrailMeshes.Add(Mesh);
        }
    }
    Damage = (bVacuum ? RagingRacer::VacuumPlasmaDamage : bRapid ? RagingRacer::RapidRocketDamage : bHeavy ? RagingRacer::TitanRocketDamage : bAcid ? RagingRacer::AcidImpactDamage : bRotary ? RagingRacer::GalePlasmaDamage : bRearNail ? RagingRacer::GaleNailDamage : bPlasma ? RagingRacer::FMirePlasmaProfile::Damage : bSalvo ? RagingRacer::MagmaRocketDamage : MicroProjectileDamage) * (IsValid(Source) ? Source->GetOffenseMultiplier() : 1.0);
}

void AGreyboxProjectile::UpdateTrail(const FVector& Position,double Seconds)
{
    using namespace RagingRacer;
    if(!bTrailEnabled||!Trail.Advance(Position,Seconds))return;
    Marker->SetRelativeScale3D(BaseMarkerScale*ProjectileVisualPulse(VisualProfile,Age));
    for(int32 I=0;I<TrailMeshes.Num();++I)
    {
        auto* Mesh=TrailMeshes[I].Get();
        if(!IsValid(Mesh))continue;
        FTrailSegment S;
        if(!Trail.Segment(I,VisualProfile.Width,S))
        {Mesh->SetVisibility(false);continue;}
        const FVector Delta=S.B-S.A;
        Mesh->SetWorldLocationAndRotation((S.A+S.B)*.5,Delta.Rotation());
        const double Width=ProjectileTrailWidth(VisualProfile,Age,I,S.Width);
        Mesh->SetWorldScale3D(FVector(Delta.Size()/100.,Width/100.,Width/100.));
        Mesh->SetVisibility(true);
    }
}

void AGreyboxProjectile::Step(double Seconds)
{
    using namespace RagingRacer;
    if (!HasAuthority() || !GetWorld() || !FMath::IsFinite(Seconds) || Seconds <= 0 || Seconds > 0.05) return;
    const double Lifetime=bPlasmaShot ? FMirePlasmaProfile::Lifetime : DefaultProjectileLifetime;
    Seconds=FMath::Min(Seconds,Lifetime-Age);
    if (Seconds<=0) { Destroy(); return; }
    Age += Seconds;
    const FVector Start = GetActorLocation();
    if (auto* Target = TargetRacer.Get(); IsValid(Target) && Target->CanBeGuidedTarget())
    {
        const FVector Delta = Target->GetActorLocation()-Start;
        SetActorRotation(FRotator(0,GuidedProjectileYaw(GetActorRotation().Yaw,Delta,Seconds),0));
    }
    else TargetRacer.Reset();
    const FVector End = Start+GetActorForwardVector()*(bVacuumShot ? VacuumPlasmaSpeed : bRapidShot ? RapidRocketSpeed : bHeavyShot ? TitanRocketSpeed : bAcidShot ? 3200.0 : bRotaryShot ? GalePlasmaSpeed : bNailShot ? GaleNailSpeed : bPlasmaShot ? FMirePlasmaProfile::Speed : MicroProjectileSpeed)*Seconds;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(GreyboxProjectile),false,this);
    if (auto* Source = SourceRacer.Get()) Query.AddIgnoredActor(Source);
    FCollisionObjectQueryParams Objects;
    Objects.AddObjectTypesToQuery(ECC_WorldStatic);
    Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
    Objects.AddObjectTypesToQuery(ECC_Pawn);
    FHitResult Hit;
    if (GetWorld()->SweepSingleByObjectType(Hit,Start,End,FQuat::Identity,Objects,FCollisionShape::MakeSphere(bHeavyShot ? 30.0 : bRotaryShot ? GalePlasmaRadius : bNailShot ? 10.0 : bPlasmaShot ? FMirePlasmaProfile::Radius : MicroProjectileRadius),Query))
    {
        auto* Target = Cast<ARacerPawn>(Hit.GetActor());
        if (IsValid(Target) && Target->IsDriveEligible())
        {
            const double Alignment = FVector::DotProduct(Target->GetActorForwardVector(),-GetActorForwardVector());
            const auto Direction = ClassifyImpact(Alignment);
            Target->ReceiveRaceDamage({Damage,bHeavyShot ? EDamageKind::Blast : bAcidShot ? EDamageKind::Corrosion : (bPlasmaShot || bRotaryShot || bVacuumShot) ? EDamageKind::Energy : EDamageKind::Projectile,Direction},SourceRacer.Get());
            if (bAcidShot && Target->IsDriveEligible()) Target->ApplyAcid(AcidDuration,AcidRate,SourceRacer.Get());
        }
        Destroy();
        return;
    }
    SetActorLocation(End);
    UpdateTrail(GetActorLocation(),Seconds);
    if (Age>=Lifetime) Destroy();
}
