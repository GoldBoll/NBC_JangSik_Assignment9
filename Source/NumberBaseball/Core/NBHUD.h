#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "NBHUD.generated.h"

class UNBGameWidget;
class UNBResultWidget;
class UUserWidget;

// 각 클라가 소유하는 위젯(게임/결과)을 생성·관리
UCLASS()
class NUMBERBASEBALL_API ANBHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

protected:
	// BP_NBHUD에서 WBP 클래스 지정
	UPROPERTY(EditDefaultsOnly, Category = "NB|UI")
	TSubclassOf<UUserWidget> GameWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "NB|UI")
	TSubclassOf<UUserWidget> ResultWidgetClass;

	UPROPERTY()
	TObjectPtr<UNBGameWidget> GameWidget;

	UPROPERTY()
	TObjectPtr<UNBResultWidget> ResultWidget;
};
