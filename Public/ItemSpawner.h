// ItemSpawner.h
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemSpawner.generated.h"

class AItemPickup;

UCLASS()
class WAVEHOMEWORK_API AItemSpawner : public AActor
{
    GENERATED_BODY()

public:
    AItemSpawner();

    // ⚡ 여기 추가
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn Settings")
    TSubclassOf<AItemPickup> ItemClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn Settings")
    float SpawnRadius = 100.f;

    void SpawnItems(int32 Count, TSubclassOf<AItemPickup> ItemClassToSpawn);
};
