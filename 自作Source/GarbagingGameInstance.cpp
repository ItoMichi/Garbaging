#include "GameInstance/GarbagingGameInstance.h"

void UGarbagingGameInstance::SetPlayMode(EGarbagingPlayMode NewPlayMode)
{
	PlayMode = NewPlayMode;
}

void UGarbagingGameInstance::SetLastGameResult(const FGarbagingGameResult& NewGameResult)
{
	LastGameResult = NewGameResult;
}
