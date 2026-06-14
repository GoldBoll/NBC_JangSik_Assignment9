#include "Core/NBGameMode.h"
#include "Core/NBGameState.h"
#include "Core/NBPlayerState.h"
#include "GameFramework/PlayerState.h"
#include "TimerManager.h"
#include "Engine/World.h"

ANBGameMode::ANBGameMode()
{
	// 클래스 기본값은 BP_NBGameMode에서 PlayerController/State 등을 지정
}

void ANBGameMode::BeginPlay()
{
	Super::BeginPlay();

	GenerateRandomNumbers();
	if (ANBGameState* GS = GetNBGameState())
		GS->ServerSetPhase(ENBGamePhase::Playing);
}

ANBGameState* ANBGameMode::GetNBGameState() const
{
	return GetGameState<ANBGameState>();
}

void ANBGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (!NewPlayer || !NewPlayer->PlayerState) return;

	// 접속 순번은 서버에서 직접 카운트 (PlayerArray.Num()은 재접속·관전자에 흔들릴 수 있음)
	NewPlayer->PlayerState->SetPlayerName(FString::Printf(TEXT("Player %d"), ++JoinCounter));
}

void ANBGameMode::ChangeName(AController* Other, const FString& S, bool bNameChange)
{
	// 엔진 로그인 흐름·클라이언트가 PostLogin 이후 이름을 덮어쓰는 것을 차단.
	// 이름은 PostLogin에서 부여한 "Player N"만 유지한다. (의도적으로 Super 미호출)
}

void ANBGameMode::GenerateRandomNumbers()
{
	SecretNumbers.Empty();

	// 1~9 풀에서 중복 없이 DigitCount개 추출
	while (SecretNumbers.Num() < DigitCount)
	{
		const int32 n = FMath::RandRange(1, 9);
		if (!SecretNumbers.Contains(n))
			SecretNumbers.Add(n);
	}

	// 서버 디버깅용 — 정답은 절대 복제하지 않고 Output Log로만 확인
	FString s;
	for (int32 n : SecretNumbers) s += FString::FromInt(n);
	UE_LOG(LogTemp, Warning, TEXT("[SERVER] Secret = %s"), *s);
}

bool ANBGameMode::ValidateInput(const FString& Input, FString& OutReason) const
{
	if (Input.Len() != DigitCount)
	{
		OutReason = FString::Printf(TEXT("%d자리를 입력하세요"), DigitCount);
		return false;
	}

	TArray<int32> seen;
	for (int32 i = 0; i < Input.Len(); i++)
	{
		const TCHAR c = Input[i];
		if (c < '1' || c > '9')
		{
			OutReason = TEXT("1~9 숫자만 가능합니다 (0/문자 불가)");
			return false;
		}
		const int32 digit = c - '0';
		if (seen.Contains(digit))
		{
			OutReason = TEXT("중복된 숫자가 있습니다");
			return false;
		}
		seen.Add(digit);
	}
	return true;
}

FString ANBGameMode::CheckAnswer(const FString& Input) const
{
	int32 Strike = 0;
	int32 Ball = 0;

	// 2중 for문: 입력 자리 i vs 정답 자리 j
	for (int32 i = 0; i < DigitCount; i++)
	{
		const int32 guessDigit = Input[i] - '0';
		for (int32 j = 0; j < SecretNumbers.Num(); j++)
		{
			if (guessDigit != SecretNumbers[j]) continue;
			if (i == j) Strike++;
			else        Ball++;
		}
	}

	if (Strike == DigitCount)        return FString::Printf(TEXT("%dS"), Strike);
	if (Strike == 0 && Ball == 0)    return TEXT("OUT");
	if (Ball == 0)                   return FString::Printf(TEXT("%dS"), Strike);
	if (Strike == 0)                 return FString::Printf(TEXT("%dB"), Ball);
	return FString::Printf(TEXT("%dS%dB"), Strike, Ball);
}

void ANBGameMode::HandleGuess(ANBPlayerState* FromPlayer, const FString& Input)
{
	if (!HasAuthority() || !FromPlayer) return;

	ANBGameState* GS = GetNBGameState();
	if (!GS || GS->GetPhase() != ENBGamePhase::Playing) return;
	if (!FromPlayer->HasTriesLeft()) return;

	// 입력 검증 실패 시 기회 차감 없이 본인에게만 안내 (Controller가 Client RPC로 처리)
	FString Reason;
	if (!ValidateInput(Input, Reason))
	{
		FromPlayer->ServerSetLastResult(FString::Printf(TEXT("재입력: %s"), *Reason));
		return;
	}

	// 유효 입력만 기회 차감 + 판정
	FromPlayer->ServerAddTry();
	const FString Result = CheckAnswer(Input);
	FromPlayer->ServerSetLastResult(Result);

	// 판정 결과를 전원에게 방송
	GS->MulticastBroadcastChat(FromPlayer->GetPlayerName(),
		FString::Printf(TEXT("%s → %s"), *Input, *Result));

	CheckGameEnd(FromPlayer);
}

void ANBGameMode::HandleChat(ANBPlayerState* FromPlayer, const FString& Msg)
{
	if (!HasAuthority() || !FromPlayer) return;
	if (ANBGameState* GS = GetNBGameState())
		GS->MulticastBroadcastChat(FromPlayer->GetPlayerName(), Msg);
}

void ANBGameMode::CheckGameEnd(ANBPlayerState* LastGuesser)
{
	ANBGameState* GS = GetNBGameState();
	if (!GS) return;

	const FString WinResult = FString::Printf(TEXT("%dS"), DigitCount);

	// 승리: 마지막 입력자가 정답 달성
	if (LastGuesser && LastGuesser->GetLastResult() == WinResult)
	{
		GS->ServerSetWinner(LastGuesser);
		GS->ServerSetPhase(ENBGamePhase::Finished);
		GS->MulticastAnnounceResult(FString::Printf(TEXT("승리: %s"), *LastGuesser->GetPlayerName()));
		ScheduleRestart();
		return;
	}

	// 무승부: 전원 기회 소진 + 승자 없음
	bool bEveryoneOut = true;
	for (APlayerState* PS : GS->PlayerArray)
	{
		if (ANBPlayerState* NBPS = Cast<ANBPlayerState>(PS))
		{
			if (NBPS->HasTriesLeft()) { bEveryoneOut = false; break; }
		}
	}

	if (bEveryoneOut)
	{
		GS->ServerSetPhase(ENBGamePhase::Finished);
		GS->MulticastAnnounceResult(TEXT("무승부 — 정답자 없음"));
		ScheduleRestart();
	}
}

void ANBGameMode::ScheduleRestart()
{
	if (!HasAuthority() || !GetWorld()) return;

	// 공지 위젯을 RestartDelay 동안 보여준 뒤 서버에서 게임 재시작
	GetWorld()->GetTimerManager().SetTimer(
		RestartTimer, this, &ANBGameMode::ResetGame, RestartDelay, false);
}

void ANBGameMode::ResetGame()
{
	if (!HasAuthority()) return;

	ANBGameState* GS = GetNBGameState();
	if (!GS) return;

	GS->ServerSetWinner(nullptr);

	for (APlayerState* PS : GS->PlayerArray)
	{
		if (ANBPlayerState* NBPS = Cast<ANBPlayerState>(PS))
			NBPS->ServerResetState();
	}

	GenerateRandomNumbers();
	GS->ServerSetPhase(ENBGamePhase::Playing);
	GS->MulticastOnGameReset();
}
