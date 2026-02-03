#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameMenuManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FMenuAction);

UCLASS()
class WAVEHOMEWORK_API UGameMenuManager : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable)
    FMenuAction OnStartClicked;

    UPROPERTY(BlueprintAssignable)
    FMenuAction OnRestartClicked;

    UPROPERTY(BlueprintAssignable)
    FMenuAction OnExitClicked;

    UFUNCTION(BlueprintCallable)
    void StartButton() { OnStartClicked.Broadcast(); }

    UFUNCTION(BlueprintCallable)
    void RestartButton() { OnRestartClicked.Broadcast(); }

    UFUNCTION(BlueprintCallable)
    void ExitButton() { OnExitClicked.Broadcast(); }
};
