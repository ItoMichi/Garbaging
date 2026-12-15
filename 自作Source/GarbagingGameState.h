#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GarbagingGameState.generated.h"

UENUM(BlueprintType)
enum class EGarbagingGamePhase : uint8
{
	Title UMETA(DisplayName = "Title"),
	Playing UMETA(DisplayName = "Playing"),
	ResultTransition UMETA(DisplayName = "ResultTransition"),
	Result UMETA(DisplayName = "Result")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChanged, int32, NewScore);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRemainingTimeChanged, float, NewRemainingTime);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGamePhaseChanged, EGarbagingGamePhase, NewGamePhase);

UCLASS()
class VRPROJECT_0503_API AGarbagingGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AGarbagingGameState();

	void SetCurrentScore(int32 NewScore);
	void SetRemainingTime(float NewRemainingTime);
	void SetGamePhase(EGarbagingGamePhase NewGamePhase);

	UFUNCTION(BlueprintPure, Category = "GameState")
	int32 GetCurrentScore() const {return CurrentScore;}

	UFUNCTION(BlueprintPure, Category = "GameState")
	float GetRemainingTime() const {return RemainingTime;}

	UFUNCTION(BlueprintPure, Category = "GameState")
	EGarbagingGamePhase GetGamePhase() const {return GamePhase;}

	UPROPERTY(BlueprintAssignable, Category = "GameState|Event")
	FOnScoreChanged OnScoreChanged;

	UPROPERTY(BlueprintAssignable, Category = "GameState|Event")
	FOnRemainingTimeChanged OnRemainingTimeChanged;

	UPROPERTY(BlueprintAssignable, Category = "GameState|Event")
	FOnGamePhaseChanged OnGamePhaseChanged;

private:
	int32 CurrentScore = 0;
	float RemainingTime = 0.0f;
	EGarbagingGamePhase GamePhase = EGarbagingGamePhase::Title;
};
