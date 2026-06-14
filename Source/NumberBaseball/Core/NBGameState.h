#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "NumberBaseballTypes.h"
#include "NBGameState.generated.h"

class APlayerState;

// 채팅/판정 한 줄이 방송될 때 위젯이 받아 로그에 추가
DECLARE_MULTICAST_DELEGATE_TwoParams(FNBChatReceived, const FString& /*Who*/, const FString& /*Msg*/);
// 승패/무승부 공지 + 리셋 알림
DECLARE_MULTICAST_DELEGATE_OneParam(FNBAnnounce, const FString& /*Message*/);
DECLARE_MULTICAST_DELEGATE(FNBGameReset);

// 방 전체가 공유하는 상태: 게임 단계 + 승자. 서버 권위 + 전 클라 복제
UCLASS()
class NUMBERBASEBALL_API ANBGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ANBGameState();

	ENBGamePhase GetPhase() const { return Phase; }
	APlayerState* GetWinner() const { return Winner; }

	// 서버 전용 상태 변경
	void ServerSetPhase(ENBGamePhase NewPhase);
	void ServerSetWinner(APlayerState* InWinner);

	// 순간 이벤트 방송 (서버에서 호출 → 전 클라 실행)
	UFUNCTION(NetMulticast, Reliable)
	void MulticastBroadcastChat(const FString& Who, const FString& Msg);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastAnnounceResult(const FString& Message);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastOnGameReset();

	// 위젯이 구독하는 클라이언트 측 이벤트
	FNBChatReceived OnChatReceived;
	FNBAnnounce OnAnnounce;
	FNBGameReset OnGameReset;

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(Replicated)
	ENBGamePhase Phase = ENBGamePhase::WaitingForPlayers;

	UPROPERTY(Replicated)
	TObjectPtr<APlayerState> Winner = nullptr;
};
