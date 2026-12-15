#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GarbagingPlayer.generated.h"

class AGarbageBase;
class AGarbageSpawnArea;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class USceneComponent;
class UThrowComponent;
class UThrowPreviewComponent;

struct FInputActionValue;

UCLASS()
class VRPROJECT_0503_API AGarbagingPlayer : public APawn
{
	GENERATED_BODY()

public:
	AGarbagingPlayer();

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PawnClientRestart() override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<USceneComponent> HoldPoint;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UThrowComponent> ThrowComponent;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UThrowPreviewComponent> ThrowPreviewComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> InputMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> GrabAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MouseMoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ThrowHeightAction;

	UPROPERTY(EditAnywhere, Category = "Aim")
	float AimSensitivity = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Aim")
	float MaxAimAngle = 60.0f;

	//Mouse Yの正方向が物理マウスを前へ動かす方向ならfalse
	UPROPERTY(EditAnywhere, Category = "Throw")
	bool bInvertThrowPowerInput = false;

	float AimYawOffset = 0.0f;

	UPROPERTY()
	TObjectPtr<AGarbageBase> HeldGarbage;

	UPROPERTY()
	TObjectPtr<AGarbageSpawnArea> GarbageSpawnArea;

	void HandleGrabStarted();
	void HandleGrabReleased();
	void HandleMouseMove(const FInputActionValue& Value);
	void HandleThrowHeight(const FInputActionValue& Value);
	FVector GetThrowDirection() const;
	void UpdateThrowPreview();
	void ClearHeldGarbage();
};
