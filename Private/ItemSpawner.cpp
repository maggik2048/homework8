//ItemSpawner.cpp
#include "ItemSpawner.h"
#include "ItemPickup.h"
#include "Engine/World.h"
#include "Kismet/KismetMathLibrary.h" // 랜덤 float range
#include "GameFramework/Actor.h"

AItemSpawner::AItemSpawner()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AItemSpawner::SpawnItems(int32 Count, TSubclassOf<AItemPickup> ItemClassToSpawn)
{
    if (!ItemClassToSpawn)
    {
        UE_LOG(LogTemp, Warning, TEXT("%s: ItemClass is NULL!"), *this->GetName());
        return;
    }

    for (int32 i = 0; i < Count; i++)
    {
        // 랜덤 오프셋 생성
        FVector Offset(
            FMath::RandRange(-SpawnRadius, SpawnRadius),
            FMath::RandRange(-SpawnRadius, SpawnRadius),
            0.f
        );

        FVector SpawnLocation = GetActorLocation() + Offset;

        // Actor Spawn
        AItemPickup* Spawned = GetWorld()->SpawnActor<AItemPickup>(
            ItemClassToSpawn,
            SpawnLocation,
            FRotator::ZeroRotator
        );

        // Spawn 결과 로그
        if (Spawned)
        {
            UE_LOG(LogTemp, Warning, TEXT("%s spawned item at %s"), *this->GetName(), *SpawnLocation.ToString());
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("%s failed to spawn item at %s"), *this->GetName(), *SpawnLocation.ToString());
        }
    }
}
