#include "UI/NBGameWidget.h"
#include "Core/NBPlayerController.h"
#include "Core/NBPlayerState.h"
#include "Core/NBGameState.h"
#include "Components/EditableTextBox.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/ScrollBox.h"
#include "TimerManager.h"

void UNBGameWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (SubmitButton)
		SubmitButton->OnClicked.AddDynamic(this, &UNBGameWidget::OnSubmitClicked);

	// 즉시 한 번 시도 후, 미완료면 복제 완료까지 0.1초 간격으로 재시도
	TryBindAll();
	if ((!bPSBound || !bGSBound) && GetWorld())
		GetWorld()->GetTimerManager().SetTimer(
			BindRetryTimer, this, &UNBGameWidget::TryBindAll, 0.1f, true);
}

void UNBGameWidget::NativeDestruct()
{
	if (UWorld* W = GetWorld())
		W->GetTimerManager().ClearTimer(BindRetryTimer);

	if (ANBPlayerState* PS = GetOwningNBPlayerState())
	{
		PS->OnTriesChanged.RemoveAll(this);
		PS->OnResultChanged.RemoveAll(this);
	}
	if (ANBGameState* GS = GetNBGameState())
	{
		GS->OnChatReceived.RemoveAll(this);
		GS->OnGameReset.RemoveAll(this);
	}
	Super::NativeDestruct();
}

ANBPlayerState* UNBGameWidget::GetOwningNBPlayerState() const
{
	APlayerController* PC = GetOwningPlayer();
	return PC ? PC->GetPlayerState<ANBPlayerState>() : nullptr;
}

ANBGameState* UNBGameWidget::GetNBGameState() const
{
	return GetWorld() ? GetWorld()->GetGameState<ANBGameState>() : nullptr;
}

void UNBGameWidget::TryBindAll()
{
	// PlayerState 바인딩 — 클라에서는 위젯보다 늦게 복제되므로 준비된 뒤에만
	if (!bPSBound)
	{
		if (ANBPlayerState* PS = GetOwningNBPlayerState())
		{
			PS->OnTriesChanged.AddUObject(this, &UNBGameWidget::HandleTriesChanged);
			PS->OnResultChanged.AddUObject(this, &UNBGameWidget::HandleResultChanged);
			bPSBound = true;
			// 구독 전에 이미 들어온 값이 있을 수 있어 현재 상태로 즉시 갱신
			HandleTriesChanged();
			HandleResultChanged();
		}
	}

	// GameState 바인딩 (채팅/리셋)
	if (!bGSBound)
	{
		if (ANBGameState* GS = GetNBGameState())
		{
			GS->OnChatReceived.AddUObject(this, &UNBGameWidget::HandleChatReceived);
			GS->OnGameReset.AddUObject(this, &UNBGameWidget::HandleGameReset);
			bGSBound = true;
		}
	}

	// 둘 다 끝나면 재시도 타이머 정리
	if (bPSBound && bGSBound)
	{
		if (UWorld* W = GetWorld())
			W->GetTimerManager().ClearTimer(BindRetryTimer);
	}
}

void UNBGameWidget::OnSubmitClicked()
{
	if (!GuessInput) return;

	const FString Input = GuessInput->GetText().ToString();
	if (Input.IsEmpty()) return;

	if (ANBPlayerController* PC = Cast<ANBPlayerController>(GetOwningPlayer()))
		PC->SubmitGuess(Input);

	GuessInput->SetText(FText::GetEmpty());
}

void UNBGameWidget::HandleTriesChanged()
{
	if (TriesText)
	{
		if (ANBPlayerState* PS = GetOwningNBPlayerState())
			TriesText->SetText(FText::FromString(PS->GetTriesText()));
	}
}

void UNBGameWidget::HandleResultChanged()
{
	if (ResultText)
	{
		if (ANBPlayerState* PS = GetOwningNBPlayerState())
			ResultText->SetText(FText::FromString(PS->GetLastResult()));
	}
}

void UNBGameWidget::HandleChatReceived(const FString& Who, const FString& Msg)
{
	AddChatLine(FString::Printf(TEXT("%s: %s"), *Who, *Msg));
}

void UNBGameWidget::HandleGameReset()
{
	if (ResultText) ResultText->SetText(FText::GetEmpty());
	HandleTriesChanged();
	AddChatLine(TEXT("--- 새 게임 시작 ---"));
}

void UNBGameWidget::AddChatLine(const FString& Line)
{
	if (!ChatLog) return;

	UTextBlock* NewLine = NewObject<UTextBlock>(ChatLog);
	if (NewLine)
	{
		NewLine->SetText(FText::FromString(Line));
		ChatLog->AddChild(NewLine);
		ChatLog->ScrollToEnd();
	}
}
