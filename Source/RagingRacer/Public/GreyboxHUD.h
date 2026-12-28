#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RaceHUDPresentation.h"
#include "PrototypeTrackGuidance.h"
#include "MenuCircuitPreview.h"
#include "GreyboxHUD.generated.h"

class UTexture2D;
class AGreyboxRaceMode;
class ARacerPawn;
namespace RagingRacer { struct FPlayerHazardWarning; struct FIncomingVolley; }

UCLASS()
class RAGINGRACER_API AGreyboxHUD : public AHUD
{
    GENERATED_BODY()
    UPROPERTY(Transient)
    TObjectPtr<UTexture2D> DriverPortrait;
    FString LoadedPortraitPath;
    RagingRacer::FMenuCircuitPreview CircuitPreview;
    bool DrawTrialResult(const AGreyboxRaceMode* Mode,
        const RagingRacer::FGreyboxHUDLayout& Layout,UFont* Font);
    bool DrawMapReplay(const AGreyboxRaceMode* Mode,const ARacerPawn* Player,
        const RagingRacer::FGreyboxHUDLayout& Layout,UFont* Font);
    void DrawDriverPortrait(const FString& DriverId,float X,float Y,float Size,float Scale);
    RagingRacer::FRaceHUDRankCue RankCue;
    RagingRacer::FRaceHUDFinishCue FinishCue;
    RagingRacer::FWrongWayCue WrongWayCue;
    void DrawIncomingVolley(const APlayerController* PC,const RagingRacer::FIncomingVolley& Volley,
        const FVector& Position,float Scale);
    void DrawHazardWarning(const APlayerController* PC,const RagingRacer::FPlayerHazardWarning& Warning,float Scale);
public:
    virtual void DrawHUD() override;
};
