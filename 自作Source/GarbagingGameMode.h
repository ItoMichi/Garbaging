#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GarbagingGameMode.generated.h"

class AGarbageBase;
class AGarbagingGameState;

UCLASS()
class VRPROJECT_0503_API AGarbagingGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AGarbagingGameMode();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartGame();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void FinishGame();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void ShowResult();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void ReturnToTitle();

	void AddScore(int32 ScoreValue);

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Game", meta = (ClampMin = "1.0"))
	float GameDuration = 60.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Game", meta = (ClampMin = "0.1"))
	float GameTimerInterval = 1.0f;

	FTimerHandle GameTimerHandle;
	float GameEndTime = 0.0f;

	UFUNCTION()
	void HandleGarbageScored(int32 ScoreValue, AGarbageBase* Garbage);

	void BindScoreAreas();
	void UpdateRemainingTime();
	void ClearGarbage();
	AGarbagingGameState* GetGarbagingGameState() const;
};
