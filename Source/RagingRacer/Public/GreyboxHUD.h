#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RaceHUDPresentation.h"
#include "PrototypeTrackGuidance.h"
#include "GreyboxHUD.generated.h"

namespace RagingRacer { struct FPlayerHazardWarning; }

UCLASS()
class RAGINGRACER_API AGreyboxHUD : public AHUD
{
    GENERATED_BODY()
    RagingRacer::FRaceHUDRankCue RankCue;
    RagingRacer::FRaceHUDFinishCue FinishCue;
    RagingRacer::FWrongWayCue WrongWayCue;
    void DrawHazardWarning(const APlayerController* PC,const RagingRacer::FPlayerHazardWarning& Warning,float Scale);
public:
    virtual void DrawHUD() override;
};
