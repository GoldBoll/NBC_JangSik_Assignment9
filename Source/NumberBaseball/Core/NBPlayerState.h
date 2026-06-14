#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "NBPlayerState.generated.h"

// 위젯이 OnRep 시점에 바인딩 갱신할 수 있도록 멀티캐스트 델리게이트 노출
DECLARE_MULTICAST_DELEGATE(FNBPlayerStateChanged);

// 플레이어별 상태: 시도 횟수와 최근 판정 결과. 서버 권위 + 전 클라 복제
UCLASS()
class NUMBERBASEBALL_API ANBPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	ANBPlayerState();

	// "[현재/최대]" 표기용 — 위젯에서 직접 호출
	int32 GetCurrentTries() const { return CurrentTries; }
	int32 GetMaxTries() const { return MaxTries; }
	FString GetTriesText() const { return FString::Printf(TEXT("[%d/%d]"), CurrentTries, MaxTries); }
	const FString& GetLastResult() const { return LastResult; }

	// 서버 전용 변경 함수 (GameMode만 호출)
	void ServerAddTry();
	void ServerSetLastResult(const FString& InResult);
	void ServerResetState();
	bool HasTriesLeft() const { return CurrentTries < MaxTries; }

	// 위젯이 구독하는 갱신 알림 (서버 직접 호출 + 클라 OnRep 양쪽에서 Broadcast)
	FNBPlayerStateChanged OnTriesChanged;
	FNBPlayerStateChanged OnResultChanged;

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(ReplicatedUsing = OnRep_Tries)
	int32 CurrentTries = 0;

	UPROPERTY(Replicated)
	int32 MaxTries = 3;

	UPROPERTY(ReplicatedUsing = OnRep_Result)
	FString LastResult;

	UFUNCTION()
	void OnRep_Tries();

	UFUNCTION()
	void OnRep_Result();
};
