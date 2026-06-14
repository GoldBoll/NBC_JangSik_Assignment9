#include "Core/NBHUD.h"
#include "UI/NBGameWidget.h"
#include "UI/NBResultWidget.h"
#include "Blueprint/UserWidget.h"

void ANBHUD::BeginPlay()
{
	Super::BeginPlay();

	// 게임 위젯은 항상 화면에, 결과 위젯은 승패 시 표시되도록 숨김 시작
	if (GameWidgetClass)
	{
		GameWidget = CreateWidget<UNBGameWidget>(GetWorld(), GameWidgetClass);
		if (GameWidget) GameWidget->AddToViewport();
	}

	if (ResultWidgetClass)
	{
		ResultWidget = CreateWidget<UNBResultWidget>(GetWorld(), ResultWidgetClass);
		if (ResultWidget)
		{
			ResultWidget->AddToViewport();
			ResultWidget->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}
