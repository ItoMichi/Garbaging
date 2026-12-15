#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GrabComponent.generated.h"

class UPrimitiveComponent;
class USceneComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGrabbed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReleased);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class VRPROJECT_0503_API UGrabComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGrabComponent();

	//指定されたHoldPointにOwnerを掴ませる
	bool Grab(USceneComponent* HoldTarget);

	//掴んでいるOwnerを離す
	void Release();
	void SetPhysicsComponent(UPrimitiveComponent* Component);

	UFUNCTION(BlueprintPure, Category = "Grab")
	bool IsGrabbed() const {return bIsGrabbed;}

	UPROPERTY(BlueprintAssignable, Category = "Grab")
	FOnGrabbed OnGrabbed;

	UPROPERTY(BlueprintAssignable, Category = "Grab")
	FOnReleased OnReleased;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<UPrimitiveComponent> PhysicsComponent;

	bool bIsGrabbed = false;
};
