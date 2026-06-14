#include "Core/NBPlayerController.h"
#include "Core/NBGameMode.h"
#include "Core/NBPlayerState.h"

void ANBPlayerController::SubmitGuess(const FString& Input)
{
	ServerSubmitGuess(Input);
}

void ANBPlayerController::SendChat(const FString& Msg)
{
	ServerSendChat(Msg);
}

bool ANBPlayerController::ServerSubmitGuess_Validate(const FString& Input)
{
	// 악의적 길이 입력 방어 (정상 범위만 통과, 세부 검증은 GameMode)
	return Input.Len() <= 16;
}

void ANBPlayerController::ServerSubmitGuess_Implementation(const FString& Input)
{
	// GameMode는 서버에만 존재 — 여기서만 접근 가능
	ANBGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<ANBGameMode>() : nullptr;
	ANBPlayerState* PS = GetPlayerState<ANBPlayerState>();
	if (GM && PS)
		GM->HandleGuess(PS, Input);
}

void ANBPlayerController::ServerSendChat_Implementation(const FString& Msg)
{
	ANBGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<ANBGameMode>() : nullptr;
	ANBPlayerState* PS = GetPlayerState<ANBPlayerState>();
	if (GM && PS)
		GM->HandleChat(PS, Msg);
}

void ANBPlayerController::ClientNotify_Implementation(const FString& Message)
{
	// 위젯 연결 전 단계 — 일단 화면 메시지로 안내
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Yellow, Message);
}
