#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Race.h"
#include "Aftershift.generated.h"

UCLASS()
class AAftershiftMode : public AGameModeBase
{
    GENERATED_BODY()
  public:
    AAftershiftMode();
};

UCLASS()
class AAftershiftHUD : public AHUD
{
    GENERATED_BODY()
  public:
    virtual void DrawHUD() override;
    virtual void Tick(float DeltaSeconds) override;

  private:
    Shift::Race Run;
};
