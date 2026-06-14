#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NBResultWidget.generated.h"

class UTextBlock;
class ANBGameState;

// 승리/무승부 공지 + 리셋 시 숨김 (UMG 애니메이션은 WBP에서 연결)
UCLASS()
class NUMBERBASEBALL_API UNBResultWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> AnnounceText;

	void HandleAnnounce(const FString& Message);
	void HandleGameReset();

	// WBP에서 등장 애니메이션을 재생하도록 BP에 노출
	UFUNCTION(BlueprintImplementableEvent, Category = "NB")
	void OnAnnouncePlayed();

private:
	ANBGameState* GetNBGameState() const;
};
