#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GarbageBase.generated.h"

class UGrabComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EGarbageState : uint8
{
	Spawned UMETA(DisplayName = "Spawned"),
	Grabbed UMETA(DisplayName = "Grabbed"),
	Thrown UMETA(DisplayName = "Thrown"),
	Settled UMETA(DisplayName = "Settled")
};

UCLASS()
class VRPROJECT_0503_API AGarbageBase : public AActor
{
	GENERATED_BODY()

public:
	AGarbageBase();

	void ThrowGarbage(const FVector& ThrowImpulse);
	bool TryMarkScored();

	UFUNCTION(BlueprintPure, Category = "Garbage")
	int32 GetScoreValue() const {return ScoreValue;}

	UFUNCTION(BlueprintPure, Category = "Garbage")
	bool IsScored() const {return bScored;}

	UFUNCTION(BlueprintPure, Category = "Garbage")
	EGarbageState GetGarbageState() const {return GarbageState;}

	float GetMassKg() const {return MassKg;}
	UGrabComponent* GetGrabComponent() const {return GrabComponent;}

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> GarbageMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UGrabComponent> GrabComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Garbage", meta = (ClampMin = "0"))
	int32 ScoreValue = 100;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Garbage", meta = (ClampMin = "0.01"))
	float MassKg = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Garbage")
	EGarbageState GarbageState = EGarbageState::Spawned;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Garbage")
	bool bScored = false;

private:
	FTimerHandle SettledCheckTimer;
	int32 StableCheckCount = 0;

	UPROPERTY(EditAnywhere, Category = "Garbage|Physics", meta = (ClampMin = "0.01"))
	float SettledCheckInterval = 0.25f;

	UPROPERTY(EditAnywhere, Category = "Garbage|Physics", meta = (ClampMin = "0.0"))
	float SettledLinearSpeedThreshold = 5.0f;

	UPROPERTY(EditAnywhere, Category = "Garbage|Physics", meta = (ClampMin = "0.0"))
	float SettledAngularSpeedThreshold = 5.0f;

	UPROPERTY(EditAnywhere, Category = "Garbage|Physics", meta = (ClampMin = "1"))
	int32 RequiredStableChecks = 3;

	UPROPERTY(EditAnywhere, Category = "Garbage|Physics|Scored", meta = (ClampMin = "0.0"))
	float ScoredSettledLinearSpeedThreshold = 25.0f;

	UPROPERTY(EditAnywhere, Category = "Garbage|Physics|Scored", meta = (ClampMin = "0.0"))
	float ScoredSettledAngularSpeedThreshold = 30.0f;

	UPROPERTY(EditAnywhere, Category = "Garbage|Physics|Scored", meta = (ClampMin = "1"))
	int32 RequiredScoredStableChecks = 2;

	UFUNCTION()
	void HandleMeshHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

	UFUNCTION()
	void HandleGrabbed();

	void StartSettledCheck();
	void CheckSettled();
	void StopSettledCheck();
	void FinishSettled();
	void SetGarbageState(EGarbageState NewState);
};
