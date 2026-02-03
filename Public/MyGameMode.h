// MyGameMode.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WaveData.h"
#include "MyGameMode.generated.h"

class AMyGameState;
class UWaveHUDManager;
class UGameMenuManager;
class AItemSpawner;

/**
 * Wave 기반 GameMode
 */
UCLASS()
class WAVEHOMEWORK_API AMyGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AMyGameMode();

protected:
    virtual void BeginPlay() override;

    /** Wave 데이터 */
    UPROPERTY(EditAnywhere, Category = "Wave")
    TArray<FWaveData> Waves;

    int32 CurrentWaveIndex = 0;
    FTimerHandle WaveTimerHandle;

    /** HUD */
    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UWaveHUDManager> HUDWidgetClass;

    UPROPERTY()
    UWaveHUDManager* CurrentHUDWidget;

    /** Menu */
    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UGameMenuManager> MenuWidgetClass;

    UPROPERTY()
    UGameMenuManager* CurrentMenuWidget;

    /** Wave 시작/종료 */
    void StartWave();
    void EndWave();
    void UpdateTimer();

    /** 모든 Spawner를 Wave 데이터에 연결 */
    void InitializeSpawners();

    /** GameState 접근 */
    AMyGameState* GetMyGameState() const;

    /** Menu 버튼 핸들러 */
    UFUNCTION()
    void OnStartClickedHandler();

    UFUNCTION()
    void OnRestartClickedHandler();

    UFUNCTION()
    void OnExitClickedHandler();
};
