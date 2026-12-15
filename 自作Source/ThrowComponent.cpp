#include "Component/ThrowComponent.h"

UThrowComponent::UThrowComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UThrowComponent::BeginTracking()
{
	//前回の投擲パワーを次のGrabへ持ち越さない
	AccumulatedMotion = 0.0f;
	bIsTracking = true;
}

void UThrowComponent::RecordMotionSample(float MotionAmount)
{
	if (!bIsTracking || FMath::IsNearlyZero(MotionAmount)){return;}

	//前方向は加算、後方向は減算してクリック中の投擲パワーを保持
	AccumulatedMotion += MotionAmount;
	AccumulatedMotion = FMath::Clamp(AccumulatedMotion, 0.0f, MaxAccumulatedMotion);
}

FVector UThrowComponent::CalculateThrowImpulse(const FVector& AimDirection) const
{
	if (!bIsTracking || AccumulatedMotion <= SMALL_NUMBER){return FVector::ZeroVector;}

	//AimDirectionは左右方向を含んだ前方向
	FVector HorizontalDirection = AimDirection;
	HorizontalDirection.Z = 0.0f;
	HorizontalDirection = HorizontalDirection.GetSafeNormal();
	if (HorizontalDirection.IsNearlyZero()){return FVector::ZeroVector;}

	//ホイールで指定した高さを独立して追加
	FVector FinalDirection = HorizontalDirection + FVector::UpVector * ThrowHeight;
	FinalDirection = FinalDirection.GetSafeNormal();

	const float ImpulseStrength = AccumulatedMotion * ImpulseScale;
	return FinalDirection * ImpulseStrength;
}

void UThrowComponent::EndTracking()
{
	bIsTracking = false;
	AccumulatedMotion = 0.0f;
}

void UThrowComponent::AdjustThrowHeight(float InputValue)
{
	ThrowHeight += InputValue * HeightStep;
	ThrowHeight = FMath::Clamp(ThrowHeight, 0.0f, 1.0f);
}

float UThrowComponent::GetThrowPowerRatio() const
{
	if (MaxAccumulatedMotion <= SMALL_NUMBER){return 0.0f;}
	return FMath::Clamp(AccumulatedMotion / MaxAccumulatedMotion, 0.0f, 1.0f);
}
