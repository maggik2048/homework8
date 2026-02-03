//WaveHUDManager.h
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WaveHUDManager.generated.h"

UCLASS()
class WAVEHOMEWORK_API UWaveHUDManager : public UUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintImplementableEvent)
    void UpdateWaveHUD(int32 Wave, int32 Time, int32 Score, float TimeRatio);
};
