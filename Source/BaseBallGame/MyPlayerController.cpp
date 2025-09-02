#include "MyPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Components/EditableTextBox.h"
#include "MyUserWidget.h"
#include "MyPlayerState.h"
#include "MyGameModeBase.h"
#include "TimerManager.h"
#include "MyGameStateBase.h"
#include "Components/TextBlock.h"



void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (IsLocalController() && WidgetClass)
	{
		ChatWidgetInstance = CreateWidget<UMyUserWidget>(this, WidgetClass);
		if (ChatWidgetInstance)
		{
			ChatWidgetInstance->AddToViewport();
		}
	}
}


void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	InputComponent->BindKey("Enter", IE_Pressed, this, &AMyPlayerController::OnEnterPressed);
}

void AMyPlayerController::OnEnterPressed()
{
	if (ChatWidgetInstance)
	{
		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(ChatWidgetInstance->InputTextBox->TakeWidget());

		SetInputMode(InputMode);
		bShowMouseCursor = true;
		bInChatMode = true;
	}
}

void AMyPlayerController::AddChatMessageSpt(const FString& Message)
{
	if (ChatWidgetInstance)
	{
		ChatWidgetInstance->AddChatMessage(Message);
		
	}
}

void AMyPlayerController::StartCountDown(float CurrentTime, const FString& PlayerName)
{
	CountDownTime = CurrentTime;
	CurrentPlayerName = PlayerName;
	UpdateCountDown();
}

void AMyPlayerController::StopCountDown()
{
	GetWorld()->GetTimerManager().ClearTimer(CountDownTimerHandle);
}

void AMyPlayerController::UpdateCountDown()
{
	CountDownTime -= 0.1f;
	FString CountdownText = FString::Printf(TEXT("%s님 차례입니다. 남은 시간: %.1f초"), *CurrentPlayerName, CountDownTime);
	ChatWidgetInstance->NoticeTextBoxSmall->SetText(FText::FromString(CountdownText));

	if (CountDownTime <= 0)
	{
		StopCountDown();
	}
	else
	{
		GetWorld()->GetTimerManager().SetTimer(CountDownTimerHandle, this, &AMyPlayerController::UpdateCountDown, 0.1f, false);
	}
}

void AMyPlayerController::Server_SendChatMessage_Implementation(const FString& Message)
{	
	AMyPlayerState* SenderPlayerState = GetPlayerState<AMyPlayerState>();
	FString SenderName = "Unknown";
	if (SenderPlayerState)
	{
		SenderName = SenderPlayerState->PlayerNameString;
	}
	FString FormattedMessage = Message;

	AMyGameModeBase* MyGameMode = GetWorld()->GetAuthGameMode<AMyGameModeBase>();
	if (MyGameMode)
	{
		FormattedMessage = MyGameMode->CheckTextValidity(Message, SenderName);
	}

	
	
	FormattedMessage = FString::Printf(TEXT("%s: %s"), *SenderName, *FormattedMessage);



	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		AMyPlayerController* PC = Cast<AMyPlayerController>(It->Get());
		if (PC)
		{
			PC->Client_DisplayChatMessage(FormattedMessage);
		}
	}
}


void AMyPlayerController::Client_DisplayChatMessage_Implementation(const FString& Message)
{
	if (ChatWidgetInstance)
	{
		ChatWidgetInstance->AddChatMessage(Message);
	}
}



void AMyPlayerController::UpdateWidget()
{
	if (!IsLocalController())
	{
		return;
	}

	const AMyGameStateBase* MyGameState = (GetWorld() ? GetWorld()->GetGameState<AMyGameStateBase>() : nullptr);
	if (!MyGameState)
	{
		return;

	}
	FString CountdownText;
	FString CountdownText2;

	if (MyGameState->NowLevel == 1)
	{
		StartCountDown(10.0f, *MyGameState->CurrentPlayerName);
		CountdownText2 = FString::Printf(TEXT("(%d / %d) 턴"), MyGameState->CurrentAnswerChance + 1, MyGameState->AnswerChanceMax);
	}
	else
	{
		StopCountDown();
		if (MyGameState->CurrentPlayerName == "0")
		{
			CountdownText = FString::Printf(TEXT("무승부"));
		}
		else if (MyGameState->CurrentPlayerName == "1")
		{
			CountdownText = FString::Printf(TEXT("상대가 없습니다"));
		}
		else
		{
			CountdownText = FString::Printf(TEXT("%s님의 승리!"), *MyGameState->CurrentPlayerName);
		}
		CountdownText2 = FString::Printf(TEXT("종료"));
	}

	ChatWidgetInstance->NoticeTextBoxSmall->SetText(FText::FromString(CountdownText));
	ChatWidgetInstance->NoticeTextBox->SetText(FText::FromString(CountdownText2));
}



void AMyPlayerController::Client_AddChatWhos_Implementation(const FString& Message)
{	
	AddChatMessageSpt(Message);
}