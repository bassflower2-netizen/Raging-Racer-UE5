#include "GreyboxHazard.h"
#include "PrototypeVisualPalette.h"
#include "Components/SceneComponent.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "PrototypeCombatGeometry.h"
#include "RacerPawn.h"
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

bool AGreyboxHazard::Initialize(ARacerPawn* Source, RagingRacer::EHazardProfile Profile)
{
    using namespace RagingRacer;
    if(!HasAuthority() || !IsValid(Source) ||
        !ResolveRearHazardImpact(Profile,Source->GetOffenseMultiplier(),Impact))return false;
    OwnerRacer=Source;
    Age=0;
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
    return true;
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

bool AGreyboxHazard::BlocksRivalManeuver(const ARacerPawn* Racer,const FVector& A,const FVector& B,double TravelSeconds) const
{
    using namespace RagingRacer;
    return IsValid(Racer)&&Racer!=OwnerRacer.Get()&&Racer->IsDriveEligible()&&Impact.Radius>0.&&
        HazardBlocksRouteChord(GetActorLocation(),A,B,Impact.Radius+HazardRouteSafetyMargin,Age,TravelSeconds);
}

bool AGreyboxHazard::PredictDamageThreatTo(const ARacerPawn* Target,RagingRacer::FDamageEvent& Event) const
{
    using namespace RagingRacer;
    if(!IsValid(Target)||Target==OwnerRacer.Get()||!Target->IsDriveEligible()||Impact.Damage<=0.||!GetWorld())return false;
    double Time=0.;
    const FVector Origin=GetActorLocation();
    if(!PredictHazardContact(Origin,Target->GetActorLocation(),Target->GetVelocity(),Impact.Radius,Age,Time))return false;
    const FVector Predicted=Target->GetActorLocation()+Target->GetVelocity()*Time;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(IncomingGroundHazard),false,this);
    FCollisionObjectQueryParams Objects;
    Objects.AddObjectTypesToQuery(ECC_WorldStatic);
    Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
    FHitResult Hit;
    if(GetWorld()->LineTraceSingleByObjectType(Hit,Origin,Predicted,Objects,Query))return false;
    const FVector Delta=Origin-Predicted;
    const auto Direction=Delta.IsNearlyZero()?EHitDirection::Unknown:
        ClassifyImpact(FVector::DotProduct(Target->GetActorForwardVector(),Delta.GetSafeNormal2D()));
    Event={Impact.Damage,Impact.Kind,Direction};
    return true;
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
        if (!HazardInRange(Delta,Impact.Radius)) continue;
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
        if (Impact.Damage>0.)
            Racer->ReceiveRaceDamage({Impact.Damage,Impact.Kind,Direction},OwnerRacer.Get());
        if (Racer->IsDriveEligible() && Impact.Duration>0.)
            Racer->ApplyRearImpairment(Impact,OwnerRacer.Get());
        Destroy();
        return;
    }
}
