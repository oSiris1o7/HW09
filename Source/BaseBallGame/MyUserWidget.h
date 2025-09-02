#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/EditableTextBox.h"
#include "Components/ScrollBox.h"
#include "MyUserWidget.generated.h"


UCLASS()
class BASEBALLGAME_API UMyUserWidget : public UUserWidget
{
	GENERATED_BODY()


public:
	UPROPERTY(meta = (BindWidget))
	class UEditableTextBox* InputTextBox;
	
	UPROPERTY(meta = (BindWidget))
	class UScrollBox* ChatScrollBox;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* NoticeTextBox;	//현황판

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* NoticeTextBoxSmall;	//안내판

public:
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void AddChatMessage(const FString& Message);
	

private:


	UFUNCTION()
	void OnTextCommitted(const FText& Text, ETextCommit::Type CommitMethod);
};
