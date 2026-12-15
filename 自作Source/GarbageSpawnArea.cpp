#include "Actor/GarbageSpawnArea.h"

#include "Actor/GarbageBase.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"

AGarbageSpawnArea::AGarbageSpawnArea()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	SpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("SpawnPoint"));
	SpawnPoint->SetupAttachment(SceneRoot);
}

void AGarbageSpawnArea::BeginPlay()
{
	Super::BeginPlay();
}

AGarbageBase* AGarbageSpawnArea::SpawnRandomGarbage()
{
	if (GarbageClasses.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("GarbageClassesが空です"));
		return nullptr;
	}

	const int32 RandomIndex = FMath::RandRange(0, GarbageClasses.Num() - 1);
	const TSubclassOf<AGarbageBase> SelectedClass = GarbageClasses[RandomIndex];
	if (!SelectedClass)
	{
		UE_LOG(LogTemp, Error, TEXT("SelectedClassがNullです"));
		return nullptr;
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AGarbageBase* SpawnedGarbage = GetWorld()->SpawnActor<AGarbageBase>(SelectedClass, SpawnPoint->GetComponentTransform(), SpawnParameters);
	if (SpawnedGarbage)
	{
		UE_LOG(LogTemp, Warning, TEXT("Garbage Spawn成功: %s"), *SpawnedGarbage->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Garbage Spawn失敗"));
	}

	return SpawnedGarbage;
}
