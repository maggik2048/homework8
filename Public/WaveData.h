#pragma once
#include "CoreMinimal.h"
#include "WaveData.generated.h"

class AItemSpawner;
class AItemPickup;

USTRUCT(BlueprintType)
struct FWaveData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    int32 TimeLimit = 60;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    int32 ItemSpawnCount = 3;

    // Wave별 Spawn할 ItemPickup BP
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    TArray<TSubclassOf<AItemPickup>> ItemClasses;

    // Wave별 Spawner Actor
    UPROPERTY()
    TArray<AItemSpawner*> Spawners;
};
