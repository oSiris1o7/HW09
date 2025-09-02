// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"



UCLASS()
class BASEBALLGAME_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()



public:
	virtual void BeginPlay() override;
	

	FString CheckTextValidity(const FString& Text, const FString& SenderName);
	
protected:
	virtual void PostLogin(APlayerController* PlayerController) override;
	virtual void Logout(AController* Exiting) override;

	

private:


	void StartGame();
	bool IsValidAnswer(const FString& Text);
	bool CheckMyTurn(const FString& SenderName);
	FString CheckAnswer(const FString& Text, bool* Win);
	void RandomAnswer();
	void TurnOver();
	void GameOver(const FString& Winner);
	
	FTimerHandle CountDownTimerHandle;
	UFUNCTION()
	void CountDownStarter();
	UFUNCTION()
	void CountDownTimer();

	void AddChatWhos(const FString& Message);
	

};
