#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RaceHUDPresentation.h"
#include "PrototypeTrackGuidance.h"
#include "GreyboxHUD.generated.h"

UCLASS()
class RAGINGRACER_API AGreyboxHUD : public AHUD
{
    GENERATED_BODY()
    RagingRacer::FRaceHUDRankCue RankCue;
    RagingRacer::FRaceHUDFinishCue FinishCue;
    RagingRacer::FWrongWayCue WrongWayCue;
public:
    virtual void DrawHUD() override;
};
