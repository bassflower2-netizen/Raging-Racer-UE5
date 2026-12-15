#include "GreyboxRaceMode.h"
#include "RacerPawn.h"
#include "GreyboxTrack.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

AGreyboxRaceMode::AGreyboxRaceMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = ARacerPawn::StaticClass();
}

void AGreyboxRaceMode::BeginPlay()
{
    Super::BeginPlay();
}

bool AGreyboxRaceMode::StartFixture()
{
    auto* PC = GetWorld()->GetFirstPlayerController();
    auto* Pawn = PC ? Cast<ARacerPawn>(PC->GetPawn()) : nullptr;
    if (!Pawn) return false;
    using namespace RagingRacer;
    // Original square test course, clockwise in UE XY coordinates.
    // Gates on straight sections, aligned with the visible track markers.
    TArray<FRaceGateGeometry> Candidate;
    const FVector Origin(2000,0,120);
    Candidate.Add({Origin, FVector::ForwardVector, 600, 300});
    Candidate.Add({FVector(5000,2000,120), FVector::RightVector,600,300});
    Candidate.Add({FVector(3000,5000,120), -FVector::ForwardVector,600,300});
    Candidate.Add({FVector(0,3000,120), -FVector::RightVector,600,300});
    if (!IsValid(Track))
    {
        Track = GetWorld()->SpawnActor<AGreyboxTrack>(FVector::ZeroVector, FRotator::ZeroRotator);
        if (!IsValid(Track)) return false;
        if (!Track->Build())
        {
            Track->Destroy();
            Track = nullptr;
            return false;
        }
    }
    const FGuid Id = FGuid::NewGuid();
    if (!Pawn->SetActorLocationAndRotation(Origin - FVector(400,0,0),
        FRotator::ZeroRotator, false, nullptr, ETeleportType::TeleportPhysics)) return false;
    Pawn->ResetDrive();
    if (!Director.Begin({Id}, Id, Candidate.Num(), 3, 3.0)) return false;
    PlayerRacer = Pawn;
    PlayerId = Id;
    Gates = MoveTemp(Candidate);
    return true;
}

void AGreyboxRaceMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    using namespace RagingRacer;
    if (Director.GetPhase() == ERacePhase::Idle && !StartFixture()) return;
    if (!IsValid(PlayerRacer)) { Director.Abort(); return; }
    if (!FMath::IsFinite(DeltaSeconds) || DeltaSeconds <= 0 ||
        Director.GetPhase() == ERacePhase::Finished || Director.GetPhase() == ERacePhase::Aborted) return;
    // Limit catch-up to avoid an unbounded physics loop after a hitch.
    constexpr double FixedStep = 1.0 / 120.0;
    Accumulator = FMath::Min(Accumulator + double(DeltaSeconds), 0.25);
    const auto Input = PlayerRacer->GetLocalDriveInput();
    while (Accumulator >= FixedStep)
    {
        Accumulator -= FixedStep;
        double RunningTime = FixedStep;
        if (Director.GetPhase() == ERacePhase::Countdown)
        {
            const double Used = FMath::Min(RunningTime, Director.GetCountdown());
            Director.Advance(Used);
            RunningTime -= Used;
        }
        if (RunningTime <= 0 || Director.GetPhase() != ERacePhase::Running) continue;
        FRacerMotion Motion;
        Motion.Racer = PlayerId;
        if (!PlayerRacer->StepDrive(Input, RunningTime, Motion.Previous,
            Motion.Current, Motion.MotionFraction))
        {
            Director.Abort();
            break;
        }
        Motion.bContinuous = true;
        Motion.bEligible = true;
        if (!FRaceMotionBatch::Advance(Director,Gates,{Motion},RunningTime))
        {
            Director.Abort();
            break;
        }
        if (Director.GetPhase() != ERacePhase::Running) break;
    }
}
