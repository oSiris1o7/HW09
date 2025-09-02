#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MyGameStateBase.generated.h"


class AMyPlayerController;
UCLASS()
class BASEBALLGAME_API AMyGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	

public:	
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastLoginMessage(const FString& PlayerName);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	float CountDownTime = 10.f;
	UPROPERTY()
	float CurrentCountDown;
	UPROPERTY(ReplicatedUsing = OnRep_CurrentCountDown)
	FString CurrentPlayerName;


	UFUNCTION()
	void OnRep_CurrentCountDown();

	UPROPERTY(Replicated)
	int32 AnswerChanceMax = 3;
	UPROPERTY(Replicated)
	int32 CurrentAnswerChance;	
	FString Answer;

	TArray<AMyPlayerController*> PlayerControllers;
	TArray<AMyPlayerController*> PartyPlayers;
	int32 CurrentPlayerIndex;
	UPROPERTY(ReplicatedUsing = OnRep_CurrentCountDown)
	int32 NowLevel;	//0:대기, 1:게임중



	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
