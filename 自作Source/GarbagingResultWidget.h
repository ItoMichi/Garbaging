#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GarbagingResultWidget.generated.h"

class UGarbagingGameInstance;
class UTextBlock;

UCLASS()
class VRPROJECT_0503_API UGarbagingResultWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ScoreText;

	UGarbagingGameInstance* GetGarbagingGameInstance() const;
};
