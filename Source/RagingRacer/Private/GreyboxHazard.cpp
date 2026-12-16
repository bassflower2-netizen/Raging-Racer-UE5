#include "GreyboxHazard.h"
#include "PrototypeVisualPalette.h"
#include "Components/SceneComponent.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "PrototypeCombatGeometry.h"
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
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
    Marker=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Marker"));
    Accent=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Accent"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
    if(Cube.Succeeded())BoxMesh=Cube.Object;
    if(Sphere.Succeeded())SphereMesh=Sphere.Object;
    if(Cylinder.Succeeded())CylinderMesh=Cylinder.Object;
    if(Cone.Succeeded())ConeMesh=Cone.Object;
    for(auto* Part:{Marker.Get(),Accent.Get()})
    {
        Part->SetupAttachment(GetRootComponent());
        Part->SetStaticMesh(BoxMesh.Get());
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetGenerateOverlapEvents(false);
        Part->SetCanEverAffectNavigation(false);
        Part->SetCastShadow(false);
    }
    Marker->SetRelativeScale3D(FVector(1.2,1.2,.12));
    Accent->SetVisibility(false);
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
    AcidRate = RagingRacer::AcidTrapRate*(IsValid(Source)?Source->GetOffenseMultiplier():1.0);
    bMagnetic = bProximity;
    bOil = bOilPatch;
    bFreezing = bFreezeMine && !bOil;
    if(ResolveHazardVisual(Profile,VisualProfile))
    {
        using S=EHazardVisualShape;
        auto* Shape=VisualProfile.Shape==S::Sphere?SphereMesh.Get():
            VisualProfile.Shape==S::Cylinder?CylinderMesh.Get():
            VisualProfile.Shape==S::Cone?ConeMesh.Get():BoxMesh.Get();
        Marker->SetStaticMesh(Shape?Shape:BoxMesh.Get());
        Marker->SetRelativeScale3D(VisualProfile.Size/100.);
        const auto C=VisualProfile.Color,A=VisualProfile.AccentColor;
        TintPrototypeMesh(Marker.Get(),0,FLinearColor(float(C.X),float(C.Y),float(C.Z)));
        bAnimateVisual=GetNetMode()!=NM_DedicatedServer&&
            !FParse::Param(FCommandLine::Get(),TEXT("RRStartupSmoke"))&&
            !FParse::Param(FCommandLine::Get(),TEXT("RRFullRaceSmoke"));
        if(bAnimateVisual)
        {
            TintPrototypeMesh(Accent.Get(),0,FLinearColor(float(A.X),float(A.Y),float(A.Z)));
            LastVisualAge=-1.;
            UpdatePresentation();
        }
    }
    Damage = ((bFreezing || bOil || bElectronic || bAcidTrap || bSporeTrap) ? 0.0 : bFireOilMine ? RagingRacer::FireOilDamage : bAdhesionMine ? RagingRacer::MagneticAdhesionDamage : bDriftNails ? RagingRacer::DriftNailDamage : bGravityMine ? RagingRacer::TitanMineDamage : bMagnetic ? RagingRacer::MagmaMineDamage : CaltropDamage) * (IsValid(Source) ? Source->GetOffenseMultiplier() : 1.0);
}

void AGreyboxHazard::UpdatePresentation()
{
    using namespace RagingRacer;
    if(!bAnimateVisual||(LastVisualAge>=0&&Age-LastVisualAge<.05))return;
    FHazardVisualPose Pose;
    if(!SampleHazardVisual(VisualProfile,Age,HazardArmSeconds,Pose))return;
    LastVisualAge=Age;
    Accent->SetRelativeLocation(Pose.AccentOffset);
    Accent->SetRelativeScale3D(Pose.AccentSize/100.);
    Accent->SetRelativeRotation(FRotator(0,Pose.AccentYaw,0));
    Accent->SetVisibility(true);
}

void AGreyboxHazard::Step(double Seconds, const TArray<ARacerPawn*>& Racers)
{
    using namespace RagingRacer;
    if (!HasAuthority() || !FMath::IsFinite(Seconds) || Seconds <= 0) return;
    Age += Seconds;
    if (Age >= HazardLifetime) { Destroy(); return; }
    UpdatePresentation();
    if (Age < HazardArmSeconds) return;
    for (auto* Racer : Racers)
    {
        if (!IsValid(Racer) || Racer == OwnerRacer.Get() || !Racer->IsDriveEligible()) continue;
        const FVector Delta = GetActorLocation() - Racer->GetActorLocation();
        if (!HazardInRange(Delta,bFireOilMine ? FireOilRadius : bAdhesionMine ? 250.0 : bDriftNails ? DriftNailRadius : bSporeTrap ? SporeTrapRadius : bGravityMine ? 280.0 : bMagnetic ? MagmaMineRadius : bElectronic ? 240.0 : (bOil || bAcidTrap) ? 220.0 : CaltropRadius)) continue;
        const double Alignment = FVector::DotProduct(Racer->GetActorForwardVector(),Delta.GetSafeNormal2D());
        const auto Direction = Delta.IsNearlyZero() ? EHitDirection::Unknown :
            ClassifyImpact(Alignment);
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
