//MyGameState.h
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MyGameState.generated.h"

UCLASS()
class WAVEHOMEWORK_API AMyGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly)
    int32 CurrentWave = 1;

    UPROPERTY(BlueprintReadOnly)
    int32 RemainingTime = 0; // int32로 변경

    UPROPERTY(BlueprintReadOnly)
    int32 Score = 0;
};
