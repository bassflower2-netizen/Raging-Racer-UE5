#pragma once
#include "CoreMinimal.h"
#include "PrototypeCombatGeometry.h"
#include "PrototypeCombatVisual.h"
#include "GameFramework/Actor.h"
#include "GreyboxProjectile.generated.h"
class ARacerPawn;
class UStaticMeshComponent;

UCLASS()
class RAGINGRACER_API AGreyboxProjectile : public AActor
{
    GENERATED_BODY()
public:
    AGreyboxProjectile();
    void Initialize(ARacerPawn* Source, ARacerPawn* Target, RagingRacer::EProjectileProfile Profile);
    void Step(double Seconds);
    RagingRacer::EDamageKind GetImpactKind() const { return ImpactKind; }
    bool IsGuidedTo(const ARacerPawn* Target) const;
    bool PredictThreatTo(const ARacerPawn* Target,double TargetRadius,RagingRacer::EDamageKind& Kind,
        RagingRacer::EHitDirection& Direction,bool& Guided) const;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Marker;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> TrailMeshes;
    RagingRacer::FProjectileTrailState Trail;
    RagingRacer::FProjectileVisualProfile VisualProfile{};
    FVector BaseMarkerScale=FVector(1.);
    bool bTrailEnabled=false;
    void UpdateTrail(const FVector& Position,double Seconds);
    TWeakObjectPtr<ARacerPawn> SourceRacer;
    TWeakObjectPtr<ARacerPawn> TargetRacer;
    double Age = 0;
    double Damage = 35;
    RagingRacer::EDamageKind ImpactKind=RagingRacer::EDamageKind::Projectile;
    RagingRacer::FProjectileBallistics Ballistics;
    bool bAcidShot = false;
    double AcidRate = 0;
};
