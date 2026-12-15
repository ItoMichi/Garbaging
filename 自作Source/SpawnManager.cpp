#include "Actor/SpawnManager.h"

ASpawnManager::ASpawnManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASpawnManager::BeginPlay()
{
	Super::BeginPlay();
}

void ASpawnManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
