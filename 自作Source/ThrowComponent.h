#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ThrowComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class VRPROJECT_0503_API UThrowComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UThrowComponent();

	//Grab開始時に今回の投擲パワーを初期化
	void BeginTracking();

	//前後の符号を含んだ入力量を投擲パワーへ加算
	void RecordMotionSample(float MotionAmount);

	//Release時に蓄積したパワーからImpulseを計算
	FVector CalculateThrowImpulse(const FVector& AimDirection) const;

	//投擲終了時に蓄積情報を破棄
	void EndTracking();

	//ホイールなどから高さを変更
	void AdjustThrowHeight(float InputValue);

	UFUNCTION(BlueprintPure, Category = "Throw")
	float GetThrowHeight() const {return ThrowHeight;}

	UFUNCTION(BlueprintPure, Category = "Throw")
	float GetAccumulatedMotion() const {return AccumulatedMotion;}

	UFUNCTION(BlueprintPure, Category = "Throw")
	float GetThrowPowerRatio() const;

private:
	//蓄積した入力量からImpulseへの倍率
	UPROPERTY(EditAnywhere, Category = "Throw", meta = (ClampMin = "0.0"))
	float ImpulseScale = 500.0f;

	//1回のGrab中に蓄積できる最大入力量
	UPROPERTY(EditAnywhere, Category = "Throw", meta = (ClampMin = "1.0"))
	float MaxAccumulatedMotion = 100.0f;

	//高さ調整量
	UPROPERTY(EditAnywhere, Category = "Throw", meta = (ClampMin = "0.01"))
	float HeightStep = 0.1f;

	//0 = ほぼ水平、1 = 高い山なり
	UPROPERTY(EditAnywhere, Category = "Throw", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float ThrowHeight = 0.35f;

	bool bIsTracking = false;
	float AccumulatedMotion = 0.0f;
};
