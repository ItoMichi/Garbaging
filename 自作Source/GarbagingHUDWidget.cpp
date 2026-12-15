#include "UI/GarbagingHUDWidget.h"

#include "Components/TextBlock.h"
#include "GameState/GarbagingGameState.h"

void UGarbagingHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	AGarbagingGameState* GarbagingGameState = GetGarbagingGameState();
	if (!GarbagingGameState){return;}

	//GameStateの変更通知を受け取る
	GarbagingGameState->OnScoreChanged.AddDynamic(this, &UGarbagingHUDWidget::HandleScoreChanged);
	GarbagingGameState->OnRemainingTimeChanged.AddDynamic(this, &UGarbagingHUDWidget::HandleRemainingTimeChanged);

	//Widget生成前に設定済みの初期値を反映
	HandleScoreChanged(GarbagingGameState->GetCurrentScore());
	HandleRemainingTimeChanged(GarbagingGameState->GetRemainingTime());
}

void UGarbagingHUDWidget::NativeDestruct()
{
	AGarbagingGameState* GarbagingGameState = GetGarbagingGameState();
	if (GarbagingGameState)
	{
		GarbagingGameState->OnScoreChanged.RemoveDynamic(this, &UGarbagingHUDWidget::HandleScoreChanged);
		GarbagingGameState->OnRemainingTimeChanged.RemoveDynamic(this, &UGarbagingHUDWidget::HandleRemainingTimeChanged);
	}

	Super::NativeDestruct();
}

void UGarbagingHUDWidget::HandleScoreChanged(int32 NewScore)
{
	if (!ScoreText){return;}
	ScoreText->SetText(FText::AsNumber(NewScore));
}

void UGarbagingHUDWidget::HandleRemainingTimeChanged(float NewRemainingTime)
{
	if (!RemainingTimeText){return;}

	const int32 DisplayTime = FMath::CeilToInt(NewRemainingTime);
	RemainingTimeText->SetText(FText::AsNumber(DisplayTime));
}

AGarbagingGameState* UGarbagingHUDWidget::GetGarbagingGameState() const
{
	if (!GetWorld()){return nullptr;}
	return GetWorld()->GetGameState<AGarbagingGameState>();
}
