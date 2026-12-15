#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ArcadeDriveState.h"
#include "RacerPawn.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UCameraComponent;
class UVehicleActionComponent;
class UVehicleCombatComponent;

// Greybox pawn. Simulation is explicitly stepped by the race coordinator.
UCLASS()
class RAGINGRACER_API ARacerPawn : public APawn
{
    GENERATED_BODY()
public:
    ARacerPawn();
    bool StepDrive(const RagingRacer::FArcadeDriveInput& Input, double Seconds,
                   FVector& OutPrevious, FVector& OutCurrent, double& OutMotionFraction);
    void ResetDrive();
    RagingRacer::FArcadeDriveInput GetLocalDriveInput() const;
    virtual FVector GetVelocity() const override { return Drive.GetVelocity(); }
protected:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent> Hull;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Body;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UVehicleActionComponent> Actions;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UVehicleCombatComponent> Combat;
private:
    RagingRacer::FArcadeDriveState Drive;
    RagingRacer::FArcadeDriveTuning Tuning;
};
