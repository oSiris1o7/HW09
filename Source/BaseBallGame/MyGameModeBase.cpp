#include "MyGameModeBase.h"
#include "MyPlayerController.h"
#include "MyPlayerState.h"
#include "MyGameStateBase.h"
#include "Kismet/GameplayStatics.h"

void AMyGameModeBase::PostLogin(APlayerController* PlayerController)
{
	Super::PostLogin(PlayerController);

	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return;
	}
	AMyPlayerController* MyPlayerController = Cast<AMyPlayerController>(PlayerController);
	if (MyPlayerController)
	{
		MyGameState->PlayerControllers.Add(MyPlayerController);

		AMyPlayerState* MyPlayerState = MyPlayerController->GetPlayerState<AMyPlayerState>();
		if (MyPlayerState)
		{
			MyPlayerState->PlayerNameString = FString::Printf(TEXT("Player%d"), MyGameState->PlayerControllers.Num());
		}

		MyGameState->MulticastRPCBroadcastLoginMessage(MyPlayerState->PlayerNameString);
		
	}
}
void AMyGameModeBase::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return;
	}
	AMyPlayerController* ExitingPlayerController = Cast<AMyPlayerController>(Exiting);
	if (ExitingPlayerController)
	{
		MyGameState->PlayerControllers.Remove(ExitingPlayerController);
	}
}



void AMyGameModeBase::BeginPlay()
{
	Super::BeginPlay();
}

FString AMyGameModeBase::CheckTextValidity(const FString& Text, const FString& SenderName)
{
	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return FString();
	}
	FString Result = "";
	bool Win = false;



	//첫단어가 @ 일 경우
	if (Text.StartsWith("@"))
	{
		//그리고 뒤에 오는게 정확히 sur 이거나 sta00일경우
		//if (Text.Len() == 4 && Text.Mid(1, 3).Equals("sur"))
		//{
		//	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("CheckTextValidity  항복처리"));
		//	UE_LOG(LogTemp, Warning, TEXT("sur"));
		//	//항복처리
		//	MyGameState->NowLevel = 0; //게임끝
		//}
		//else 
		if (Text.Mid(1, 3).Equals("sta"))
		{
			//타이밍이 맞는지 체크하고
			if (MyGameState->NowLevel == 0)
			{
				if (Text.Len() > 4 && FChar::IsDigit(Text[4]))
				{
					int32 NewMax = FCString::Atoi(*Text.Mid(4, 1));
					if (Text.Len() > 5 && FChar::IsDigit(Text[5]))
					{
						NewMax = FCString::Atoi(*Text.Mid(4, 2));
					}

					NewMax = FMath::Clamp(NewMax, 1, 99);
					MyGameState->AnswerChanceMax = NewMax; 
				}
				//그 외의경우 걍 기존값으로 시작
				StartGame();
			}
		}
		else if (MyGameState->NowLevel == 1 && IsValidAnswer(Text) && CheckMyTurn(SenderName))
		{	
			Result = CheckAnswer(Text.Mid(1, 3), &Win);
			if (Win)
			{
				GameOver(SenderName);
			}
			else
			{
				TurnOver();
			}

		}
	}

	Result = Text + "  " + Result;

	return Result;
}


void AMyGameModeBase::StartGame()
{
	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return;
	}

	if (MyGameState->PlayerControllers.Num() <= 1)
	{
		MyGameState->CurrentPlayerName = "1";
		return;
	}


	MyGameState->NowLevel = 1;
	RandomAnswer();

	MyGameState->PartyPlayers = MyGameState->PlayerControllers;
	MyGameState->CurrentPlayerIndex = 0;
	MyGameState->CurrentAnswerChance = 0;


	for (APlayerState* PSBase : GameState->PlayerArray)
	{
		AMyPlayerState* PS = Cast<AMyPlayerState>(PSBase);
		if (PS)
		{
			PS->AnswerTry = 0;
			PS->AnswerTryMax = MyGameState->AnswerChanceMax;
		}
	}
	
	CountDownStarter();
}

bool AMyGameModeBase::IsValidAnswer(const FString& Text)
{
	if (Text.Len() != 4)
	{
		return false;
	}
	for (int32 i = 1; i < 4; i++)
	{
		if (!FChar::IsDigit(Text[i]))
		{
			return false;
		}
	}
	for (int32 i = 1; i < 4; i++)
	{
		for (int32 j = i + 1; j < 4; j++)
		{
			if (Text[i] == Text[j])
			{
				return false;
			}
		}
	}
	return true;
}

bool AMyGameModeBase::CheckMyTurn(const FString& SenderName)
{
	if (SenderName == GetGameState<AMyGameStateBase>()->CurrentPlayerName)
	{
		return true;
	}
	return false;
}

FString AMyGameModeBase::CheckAnswer(const FString& Text, bool* Win)
{
	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return FString();
	}
	//정답체크
	int strike = 0;
	int ball = 0;

	for (int i = 0; i < 3; i++)
	{
		if (Text[i] == MyGameState->Answer[i])
		{
			strike++;
		}
		else if (MyGameState->Answer.Contains(FString::Chr(Text[i])))
		{
			ball++;
		}
	}

	if (strike == 3)
	{
		*Win = true;
		return FString("   HOMERUN");
	}
	else if (strike == 0 && ball == 0)
	{
		*Win = false;		
		return FString("   OUT");
	}
	else
	{
		*Win = false;
		return FString::Printf(TEXT("   %dS %dB"), strike, ball);
	}



	
}

void AMyGameModeBase::RandomAnswer()
{
	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return;
	}
	TArray<int32> Digits;
	while (Digits.Num() < 3)
	{
		int32 NewDigit = FMath::RandRange(0, 9);
		if (!Digits.Contains(NewDigit))
		{
			Digits.Add(NewDigit);
		}
	}
	MyGameState->Answer = FString::Printf(TEXT("%d%d%d"), Digits[0], Digits[1], Digits[2]);


	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, *FString::Printf(TEXT("답은%s"), *MyGameState->Answer));
	UE_LOG(LogTemp, Warning, TEXT("답은%s"), *MyGameState->Answer);
}

void AMyGameModeBase::TurnOver()
{
	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return;
	}
	

	for (APlayerState* PSBase : GameState->PlayerArray)
	{
		AMyPlayerState* PS = Cast<AMyPlayerState>(PSBase);
		if (PS && PS->PlayerNameString == MyGameState->CurrentPlayerName)
		{
			PS->AnswerTry++;
			FString Result = FString::Printf(TEXT("기회소모 (%d / %d)"), PS->GetCurrentTryCount(), PS->GetCurrentTryMaxCount());
			AddChatWhos(Result);
			break;
		}
	}
	



	MyGameState->CurrentPlayerIndex++;

	while (MyGameState->CurrentPlayerIndex < MyGameState->PartyPlayers.Num())
	{	
		if (MyGameState->PartyPlayers[MyGameState->CurrentPlayerIndex]->IsValidLowLevel())
		{
			//유효하면 
			break;
		}
		//유효하지 않으면 다음 인덱스로
		MyGameState->CurrentPlayerIndex++;
	}
	UE_LOG(LogTemp, Warning, TEXT("턴오버시작1"));
	if (MyGameState->CurrentPlayerIndex >= MyGameState->PartyPlayers.Num())
	{
		MyGameState->CurrentPlayerIndex = 0;
		MyGameState->CurrentAnswerChance++;
		UE_LOG(LogTemp, Warning, TEXT("턴오버시작2"));
		if (MyGameState->CurrentAnswerChance == MyGameState->AnswerChanceMax)
		{
			//무승부 처리
			UE_LOG(LogTemp, Warning, TEXT("무승부처리"));
			GameOver(TEXT("0"));
			return;
		}
	}

	//다음 플레이어의 카운트 다운시작
	CountDownStarter();
}

void AMyGameModeBase::GameOver(const FString& Winner)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("카운트다운 종료"));
	UE_LOG(LogTemp, Warning, TEXT("게임오버처리"));
	GetWorld()->GetTimerManager().ClearTimer(CountDownTimerHandle);

	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return;
	}
	MyGameState->NowLevel = 0;
	MyGameState->CurrentPlayerName = " ";
	MyGameState->CurrentPlayerName = Winner;

	UE_LOG(LogTemp, Warning, TEXT("게임오버처리 끝"));
}


void AMyGameModeBase::CountDownStarter()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("카운트다운 스타트"));
	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return;
	}
	MyGameState->CurrentPlayerName = MyGameState->PartyPlayers[MyGameState->CurrentPlayerIndex]->GetPlayerState<AMyPlayerState>()->PlayerNameString;

	MyGameState->CurrentCountDown = MyGameState->CountDownTime;

	GetWorld()->GetTimerManager().SetTimer(CountDownTimerHandle, this, &AMyGameModeBase::CountDownTimer, 0.1f, true);
}

void AMyGameModeBase::CountDownTimer()
{
	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return;
	}
	MyGameState->CurrentCountDown -= 0.1f;
	//UI에 적용해줘야함
	if (MyGameState->CurrentCountDown <= 0)
	{
		//타이머 종료
		GetWorld()->GetTimerManager().ClearTimer(CountDownTimerHandle);
		AddChatWhos(TEXT("시간초과!"));
		TurnOver();
	}
}


void AMyGameModeBase::AddChatWhos(const FString& Message)
{
	AMyGameStateBase* MyGameState = GetGameState<AMyGameStateBase>();
	if (!MyGameState)
	{
		return;
	}
	FString FormattedMessage = FString::Printf(TEXT("%s님 %s"), *MyGameState->CurrentPlayerName, *Message);


	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		AMyPlayerController* PC = Cast<AMyPlayerController>(It->Get());
		if (PC)
		{
			PC->Client_AddChatWhos(FormattedMessage);
		}
	}
}