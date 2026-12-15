#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GreyboxHUD.generated.h"

UCLASS()
class RAGINGRACER_API AGreyboxHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
