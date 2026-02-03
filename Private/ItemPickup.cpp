//ItemPickup.cpp
#include "ItemPickup.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "MyGameState.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

AItemPickup::AItemPickup()
{
    PrimaryActorTick.bCanEverTick = false;

    Collision = CreateDefaultSubobject<USphereComponent>("Collision");
    RootComponent = Collision;
    Collision->SetSphereRadius(50.f);
    Collision->SetCollisionProfileName("OverlapAll");

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
    Mesh->SetupAttachment(RootComponent);

    Collision->OnComponentBeginOverlap.AddDynamic(this, &AItemPickup::OnOverlap);

    bCollected = false;
}

void AItemPickup::OnOverlap(UPrimitiveComponent*, AActor* OtherActor, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (!OtherActor || bCollected) return;

    bCollected = true;

    AMyGameState* GS = GetWorld()->GetGameState<AMyGameState>();
    if (GS)
    {
        GS->Score += 10;
        UE_LOG(LogTemp, Warning, TEXT("Item collected! Current Score: %d, Actor: %s"), GS->Score, *GetName());
    }

    Destroy();
}
