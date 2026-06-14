#pragma once

#include "CoreMinimal.h"
#include "NumberBaseballTypes.generated.h"

// 게임 진행 단계 — GameState가 Replicated로 전 클라에 공유
UENUM(BlueprintType)
enum class ENBGamePhase : uint8
{
	WaitingForPlayers	UMETA(DisplayName = "대기"),
	Playing				UMETA(DisplayName = "진행"),
	Finished			UMETA(DisplayName = "종료")
};
