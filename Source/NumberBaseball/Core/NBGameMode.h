#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Engine/TimerHandle.h"
#include "NBGameMode.generated.h"

class ANBPlayerState;
class ANBGameState;

// 모든 규칙 로직의 단일 소유자. 서버에만 존재
UCLASS()
class NUMBERBASEBALL_API ANBGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANBGameMode();

	// PlayerController가 Server RPC로 호출 → 입력 검증 + 판정 + 상태 갱신
	void HandleGuess(ANBPlayerState* FromPlayer, const FString& Input);
	void HandleChat(ANBPlayerState* FromPlayer, const FString& Msg);

protected:
	virtual void BeginPlay() override;

	// 접속 순서대로 "Player 1", "Player 2" 읽기 좋은 이름 부여 (기본 GUID 이름 대체)
	virtual void PostLogin(APlayerController* NewPlayer) override;

	// 부여한 이름이 엔진/클라에 의해 되돌려지지 않도록 잠금 (Super 미호출)
	virtual void ChangeName(AController* Other, const FString& S, bool bNameChange) override;

	// 1~9, 중복 없는 3자리 비밀 숫자 생성 (서버 전용, 비복제)
	void GenerateRandomNumbers();

	// 입력 3자리를 SecretNumbers와 2중 for문 비교 → "3S" / "1S1B" / "OUT"
	FString CheckAnswer(const FString& Input) const;

	// 길이=3, 1~9, 중복 없음 검사. 실패 시 false + 사유 반환
	bool ValidateInput(const FString& Input, FString& OutReason) const;

	// 승리/무승부 판정 후 공지
	void CheckGameEnd(ANBPlayerState* LastGuesser);

	// 데이터 초기화 + 정답 재생성 + 전 클라 위젯 리셋
	void ResetGame();

	// 게임 종료(승리/무승부) 후 RestartDelay 뒤 ResetGame 자동 호출 예약
	void ScheduleRestart();

private:
	// 비복제: 서버 메모리에만 보관 (클라 유출 = 치팅)
	TArray<int32> SecretNumbers;

	UPROPERTY(EditDefaultsOnly, Category = "Rules")
	int32 DigitCount = 3;

	// 접속 순번 카운터 (서버 전용) — "Player N" 부여용
	int32 JoinCounter = 0;

	// 게임 종료 후 자동 재시작까지 대기 시간(초) — 공지 위젯을 보여줄 여유
	UPROPERTY(EditDefaultsOnly, Category = "Rules")
	float RestartDelay = 5.f;

	FTimerHandle RestartTimer;

	ANBGameState* GetNBGameState() const;
};
