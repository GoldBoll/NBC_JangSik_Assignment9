#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Engine/TimerHandle.h"
#include "NBGameWidget.generated.h"

class UEditableTextBox;
class UButton;
class UTextBlock;
class UScrollBox;
class ANBPlayerState;
class ANBGameState;

// 입력창·전송버튼·채팅로그·판정결과·시도수를 담당하는 게임 메인 위젯
UCLASS()
class NUMBERBASEBALL_API UNBGameWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	// WBP에서 같은 이름 위젯을 배치하면 자동 바인딩
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableTextBox> GuessInput;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SubmitButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TriesText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ResultText;

	// 채팅/판정 로그가 쌓이는 스크롤 박스 (선택)
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UScrollBox> ChatLog;

	UFUNCTION()
	void OnSubmitClicked();

	// 델리게이트 콜백
	void HandleTriesChanged();
	void HandleResultChanged();
	void HandleChatReceived(const FString& Who, const FString& Msg);
	void HandleGameReset();

private:
	ANBPlayerState* GetOwningNBPlayerState() const;
	ANBGameState* GetNBGameState() const;

	// 클라에서 PlayerState/GameState는 위젯보다 늦게 복제될 수 있어, 준비될 때까지 재시도 바인딩
	void TryBindAll();
	void AddChatLine(const FString& Line);

	bool bPSBound = false;
	bool bGSBound = false;
	FTimerHandle BindRetryTimer;
};
