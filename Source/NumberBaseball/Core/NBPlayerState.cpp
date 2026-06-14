#include "Core/NBPlayerState.h"
#include "Net/UnrealNetwork.h"

ANBPlayerState::ANBPlayerState()
{
	// PlayerState는 기본 복제됨. 명시적으로 표시
	bReplicates = true;
}

void ANBPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ANBPlayerState, CurrentTries);
	DOREPLIFETIME(ANBPlayerState, MaxTries);
	DOREPLIFETIME(ANBPlayerState, LastResult);
}

void ANBPlayerState::ServerAddTry()
{
	if (!HasAuthority()) return;
	CurrentTries++;
	// OnRep은 원격 클라에서만 불리므로 서버 본인 위젯은 직접 알림
	OnTriesChanged.Broadcast();
}

void ANBPlayerState::ServerSetLastResult(const FString& InResult)
{
	if (!HasAuthority()) return;
	LastResult = InResult;
	OnResultChanged.Broadcast();
}

void ANBPlayerState::ServerResetState()
{
	if (!HasAuthority()) return;
	CurrentTries = 0;
	LastResult.Empty();
	OnTriesChanged.Broadcast();
	OnResultChanged.Broadcast();
}

void ANBPlayerState::OnRep_Tries()
{
	OnTriesChanged.Broadcast();
}

void ANBPlayerState::OnRep_Result()
{
	OnResultChanged.Broadcast();
}
