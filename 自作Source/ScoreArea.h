#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ScoreArea.generated.h"

class AGarbageBase;
class UBoxComponent;
class UPrimitiveComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGarbageScored, int32, ScoreValue, AGarbageBase*, Garbage);

UCLASS()
class VRPROJECT_0503_API AScoreArea : public AActor
{
	GENERATED_BODY()

public:
	AScoreArea();

	UPROPERTY(BlueprintAssignable, Category = "Score")
	FOnGarbageScored OnGarbageScored;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UBoxComponent> ScoreCollision;

	UFUNCTION()
	void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
