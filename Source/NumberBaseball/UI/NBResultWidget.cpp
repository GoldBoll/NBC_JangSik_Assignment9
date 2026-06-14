#include "UI/NBResultWidget.h"
#include "Core/NBGameState.h"
#include "Components/TextBlock.h"

void UNBResultWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (ANBGameState* GS = GetNBGameState())
	{
		GS->OnAnnounce.AddUObject(this, &UNBResultWidget::HandleAnnounce);
		GS->OnGameReset.AddUObject(this, &UNBResultWidget::HandleGameReset);
	}
}

void UNBResultWidget::NativeDestruct()
{
	if (ANBGameState* GS = GetNBGameState())
	{
		GS->OnAnnounce.RemoveAll(this);
		GS->OnGameReset.RemoveAll(this);
	}
	Super::NativeDestruct();
}

ANBGameState* UNBResultWidget::GetNBGameState() const
{
	return GetWorld() ? GetWorld()->GetGameState<ANBGameState>() : nullptr;
}

void UNBResultWidget::HandleAnnounce(const FString& Message)
{
	if (AnnounceText)
		AnnounceText->SetText(FText::FromString(Message));

	SetVisibility(ESlateVisibility::HitTestInvisible);
	OnAnnouncePlayed();
}

void UNBResultWidget::HandleGameReset()
{
	SetVisibility(ESlateVisibility::Hidden);
}
