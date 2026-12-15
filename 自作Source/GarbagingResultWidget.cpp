#include "UI/GarbagingResultWidget.h"

#include "Components/TextBlock.h"
#include "GameInstance/GarbagingGameInstance.h"

void UGarbagingResultWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UGarbagingGameInstance* GarbagingGameInstance = GetGarbagingGameInstance();
	if (!GarbagingGameInstance || !ScoreText){return;}

	//保存された最終スコアを表示
	const FGarbagingGameResult& GameResult = GarbagingGameInstance->GetLastGameResult();
	ScoreText->SetText(FText::AsNumber(GameResult.Score));
}

UGarbagingGameInstance* UGarbagingResultWidget::GetGarbagingGameInstance() const
{
	if (!GetWorld()){return nullptr;}
	return GetWorld()->GetGameInstance<UGarbagingGameInstance>();
}
