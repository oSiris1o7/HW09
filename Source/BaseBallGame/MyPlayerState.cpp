#include "MyPlayerState.h"
#include "Net/UnrealNetwork.h"


int32 AMyPlayerState::GetCurrentTryCount() const
{
	return AnswerTry; 
}
int32 AMyPlayerState::GetCurrentTryMaxCount() const 
{
	return AnswerTryMax; 
}

void AMyPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMyPlayerState, AnswerTry);
	DOREPLIFETIME(AMyPlayerState, AnswerTryMax);
}
