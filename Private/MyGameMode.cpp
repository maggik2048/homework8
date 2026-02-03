//MyGameMode.cpp
#include "MyGameMode.h"
#include "MyGameState.h"
#include "WaveHUDManager.h"
#include "GameMenuManager.h"
#include "ItemPickup.h"
#include "ItemSpawner.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "TimerManager.h"
#include "Engine/World.h"

AMyGameMode::AMyGameMode()
{
    GameStateClass = AMyGameState::StaticClass();

    // 기본 Wave 데이터
    FWaveData Wave1; Wave1.TimeLimit = 60; Wave1.ItemSpawnCount = 3;
    FWaveData Wave2; Wave2.TimeLimit = 45; Wave2.ItemSpawnCount = 2;
    FWaveData Wave3; Wave3.TimeLimit = 30; Wave3.ItemSpawnCount = 1;
    Waves.Add(Wave1);
    Waves.Add(Wave2);
    Waves.Add(Wave3);
}

void AMyGameMode::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogTemp, Warning, TEXT("MyGameMode BeginPlay CALLED"));

    // **WaveData Spawners 자동 연결**
    InitializeSpawners();


    


    // HUD 생성
    if (HUDWidgetClass)
    {
        CurrentHUDWidget = CreateWidget<UWaveHUDManager>(GetWorld(), HUDWidgetClass);
        if (CurrentHUDWidget) CurrentHUDWidget->AddToViewport();
    }

    // Menu 생성
    if (MenuWidgetClass)
    {
        CurrentMenuWidget = CreateWidget<UGameMenuManager>(GetWorld(), MenuWidgetClass);
        if (CurrentMenuWidget)
        {
            CurrentMenuWidget->AddToViewport();
            CurrentMenuWidget->OnStartClicked.AddDynamic(this, &AMyGameMode::OnStartClickedHandler);
            CurrentMenuWidget->OnRestartClicked.AddDynamic(this, &AMyGameMode::OnRestartClickedHandler);
            CurrentMenuWidget->OnExitClicked.AddDynamic(this, &AMyGameMode::OnExitClickedHandler);
        }
    }

    // Wave 시작
    StartWave();
}

// ===================== Wave Spawner 초기화 =====================
void AMyGameMode::InitializeSpawners()
{
    TArray<AActor*> FoundSpawners;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AItemSpawner::StaticClass(), FoundSpawners);

    UE_LOG(LogTemp, Warning, TEXT("Found %d ItemSpawners in the world"), FoundSpawners.Num());

    for (int32 WaveIndex = 0; WaveIndex < Waves.Num(); WaveIndex++)
    {
        Waves[WaveIndex].Spawners.Empty();

        // 모든 Wave에 모든 Spawner 연결 (필요시 Wave별 조건으로 나눌 수 있음)
        for (AActor* Actor : FoundSpawners)
        {
            if (AItemSpawner* Spawner = Cast<AItemSpawner>(Actor))
            {
                Waves[WaveIndex].Spawners.Add(Spawner);
            }
        }

        UE_LOG(LogTemp, Warning, TEXT("Wave %d: Assigned %d Spawners"), WaveIndex + 1, Waves[WaveIndex].Spawners.Num());
    }
}

// ===================== Wave 시작 =====================
void AMyGameMode::StartWave()
{
    if (!Waves.IsValidIndex(CurrentWaveIndex))
    {
        UE_LOG(LogTemp, Warning, TEXT("LEVEL CLEAR"));
        if (CurrentHUDWidget)
            CurrentHUDWidget->UpdateWaveHUD(0, 0, 0, 0.f);
        return;
    }

    UE_LOG(LogTemp, Warning, TEXT("Starting Wave %d"), CurrentWaveIndex + 1);

    // 1️⃣ 기존 아이템 삭제 + Overlap 점수 방지
    TArray<AActor*> ExistingItems;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AItemPickup::StaticClass(), ExistingItems);
    for (AActor* Item : ExistingItems)
    {
        if (AItemPickup* Pickup = Cast<AItemPickup>(Item))
            Pickup->bCollected = true;  // 점수 중복 방지
        if (Item)
            Item->Destroy();
    }

    // 2️⃣ GameState 업데이트
    AMyGameState* GS = GetMyGameState();
    if (!GS) return;

    GS->CurrentWave = CurrentWaveIndex + 1;
    GS->RemainingTime = Waves[CurrentWaveIndex].TimeLimit;

    if (CurrentHUDWidget)
        CurrentHUDWidget->UpdateWaveHUD(GS->CurrentWave, GS->RemainingTime, GS->Score, 1.f);

    // 3️⃣ WaveData 기반 Spawner & ItemClass Spawn
    FWaveData& Wave = Waves[CurrentWaveIndex];
    for (int32 i = 0; i < Wave.Spawners.Num(); i++)
    {
        AItemSpawner* Spawner = Wave.Spawners[i];
        if (!Spawner) continue;

        TSubclassOf<AItemPickup> ItemClass = Wave.ItemClasses.IsValidIndex(i) ? Wave.ItemClasses[i] : nullptr;
        if (!ItemClass)
        {
            UE_LOG(LogTemp, Warning, TEXT("Wave %d: Spawner %s has no ItemClass!"), CurrentWaveIndex + 1, *Spawner->GetName());
            continue;
        }

        Spawner->SpawnItems(Wave.ItemSpawnCount, ItemClass);
    }

    // 4️⃣ 타이머 시작
    GetWorldTimerManager().ClearTimer(WaveTimerHandle);
    GetWorldTimerManager().SetTimer(WaveTimerHandle, this, &AMyGameMode::UpdateTimer, 1.f, true);

    UE_LOG(LogTemp, Warning, TEXT("Wave %d started! TimeLimit=%d"), GS->CurrentWave, GS->RemainingTime);
}

// ===================== Wave 타이머 =====================
void AMyGameMode::UpdateTimer()
{
    AMyGameState* GS = GetMyGameState();
    if (!GS) return;

    GS->RemainingTime = FMath::Max(0, GS->RemainingTime - 1);

    float TimeRatio = 0.f;
    if (Waves[CurrentWaveIndex].TimeLimit > 0)
    {
        TimeRatio = FMath::Clamp(
            (float)GS->RemainingTime / (float)Waves[CurrentWaveIndex].TimeLimit,
            0.f, 1.f
        );
    }

    if (CurrentHUDWidget)
        CurrentHUDWidget->UpdateWaveHUD(GS->CurrentWave, GS->RemainingTime, GS->Score, TimeRatio);

    if (GS->RemainingTime <= 0)
        EndWave();
}

// ===================== Wave 종료 =====================
void AMyGameMode::EndWave()
{
    GetWorldTimerManager().ClearTimer(WaveTimerHandle);
    CurrentWaveIndex++;
    StartWave();
}

// ===================== GameState Getter =====================
AMyGameState* AMyGameMode::GetMyGameState() const
{
    return GetGameState<AMyGameState>();
}

// ===================== Menu Button Handlers =====================
void AMyGameMode::OnStartClickedHandler() { StartWave(); }
void AMyGameMode::OnRestartClickedHandler() { EndWave(); }
void AMyGameMode::OnExitClickedHandler()
{
    UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, true);
}
