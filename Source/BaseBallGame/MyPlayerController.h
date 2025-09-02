#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"


UCLASS()
class BASEBALLGAME_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class UMyUserWidget> WidgetClass;


public:


	virtual void BeginPlay() override;


protected:
	virtual void SetupInputComponent() override;


public:

	UFUNCTION()
	void OnEnterPressed();

	UPROPERTY()
	class UMyUserWidget* ChatWidgetInstance;


	UPROPERTY()
	bool bInChatMode = false;

	UFUNCTION(Server, Reliable)
	void Server_SendChatMessage(const FString& Message);

	UFUNCTION(Client, Reliable)
	void Client_DisplayChatMessage(const FString& Message);
	

	void AddChatMessageSpt(const FString& Message);

	FTimerHandle CountDownTimerHandle;
	float CountDownTime = 10.f;
	FString CurrentPlayerName;
	void StartCountDown(float CurrentTime, const FString& PlayerName);
	void StopCountDown();
	void UpdateCountDown();

	void UpdateWidget();
	
	UFUNCTION(Client, Reliable)
	void Client_AddChatWhos(const FString& Message);

};
