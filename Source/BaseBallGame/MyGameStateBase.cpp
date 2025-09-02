#include "MyGameStateBase.h"
#include "MyPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "MyUserWidget.h"
#include "Net/UnrealNetwork.h"
#include "Components/TextBlock.h"

void AMyGameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& PlayerName)
{
	if (HasAuthority() == false)
	{
		APlayerController* MyPC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (MyPC)
		{
			AMyPlayerController* MyPlayerController = Cast<AMyPlayerController>(MyPC);
			if (MyPlayerController && MyPlayerController->ChatWidgetInstance)
			{
				FString WelcomeMessage = FString::Printf(TEXT("%s has joined the game."), *PlayerName);
				MyPlayerController->ChatWidgetInstance->AddChatMessage(WelcomeMessage);
			}
		}
	}
}

void AMyGameStateBase::OnRep_CurrentCountDown()
{	
	APlayerController* MyPC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (MyPC)
	{
		AMyPlayerController* MyPlayerController = Cast<AMyPlayerController>(MyPC);
		if (MyPlayerController && MyPlayerController->ChatWidgetInstance)
		{
			MyPlayerController->UpdateWidget();
		}
	}
}

void AMyGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	//DOREPLIFETIME(AMyGameStateBase, CurrentCountDown);
	DOREPLIFETIME_WITH_PARAMS(AMyGameStateBase, CurrentPlayerName, FDoRepLifetimeParams(ELifetimeCondition::COND_None));
	DOREPLIFETIME(AMyGameStateBase, AnswerChanceMax);
	DOREPLIFETIME(AMyGameStateBase, CurrentAnswerChance);
	DOREPLIFETIME_WITH_PARAMS(AMyGameStateBase, NowLevel, FDoRepLifetimeParams(ELifetimeCondition::COND_None));

}
