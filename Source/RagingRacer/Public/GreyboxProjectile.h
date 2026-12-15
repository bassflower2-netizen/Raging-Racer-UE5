#pragma once
#include "CoreMinimal.h"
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
    void Initialize(ARacerPawn* Source, ARacerPawn* Target, bool bPlasma = false, bool bSalvo = false, bool bRotary = false, bool bRearNail = false, bool bAcid = false, bool bHeavy = false, bool bRapid = false, bool bVacuum = false);
    void Step(double Seconds);
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Marker;
    TWeakObjectPtr<ARacerPawn> SourceRacer;
    TWeakObjectPtr<ARacerPawn> TargetRacer;
    double Age = 0;
    double Damage = 35;
    bool bPlasmaShot = false;
    bool bSalvoShot = false;
    bool bRotaryShot = false;
    bool bNailShot = false;
    bool bAcidShot = false;
    bool bHeavyShot = false;
    bool bRapidShot = false;
    bool bVacuumShot = false;
    double AcidRate = 0;
};
