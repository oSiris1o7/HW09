#include "MyUserWidget.h"
#include "Components/EditableTextBox.h"
#include "MyPlayerController.h"
#include "Blueprint/WidgetTree.h"
#include "Components/TextBlock.h"


void UMyUserWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (InputTextBox)
	{
		InputTextBox->OnTextCommitted.AddDynamic(this, &UMyUserWidget::OnTextCommitted);
	}
}


	
void UMyUserWidget::AddChatMessage(const FString& Message)
{
	if (ChatScrollBox)
	{
		UTextBlock* NewMessage = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
		if (NewMessage)
		{
			NewMessage->SetText(FText::FromString(Message));
			ChatScrollBox->AddChild(NewMessage);
			ChatScrollBox->ScrollToEnd();
		}
	}
}


void UMyUserWidget::OnTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	FString EnumString = StaticEnum<ETextCommit::Type>()->GetNameStringByValue((int64)CommitMethod);

	if (CommitMethod == ETextCommit::OnEnter)
	{
		AMyPlayerController* PlayerController = Cast<AMyPlayerController>(GetOwningPlayer());
		if (PlayerController)
		{
			if (!Text.IsEmpty())
			{
				PlayerController->Server_SendChatMessage(Text.ToString());
			}
			FInputModeGameOnly InputMode;
			PlayerController->SetInputMode(InputMode);
			PlayerController->bShowMouseCursor = false;
			PlayerController->bInChatMode = false;
			
		}
		
		

		InputTextBox->SetText(FText::GetEmpty());
	}
}

