#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MyPlayerState.generated.h"


UCLASS()
class BASEBALLGAME_API AMyPlayerState : public APlayerState
{
	GENERATED_BODY()

public:

	FString PlayerNameString;

	//필요없지만...

	UPROPERTY(Replicated)
	int32 AnswerTry = 0;
	UPROPERTY(Replicated)
	int32 AnswerTryMax = 3;

	int32 GetCurrentTryCount() const;
	int32 GetCurrentTryMaxCount() const;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

};
