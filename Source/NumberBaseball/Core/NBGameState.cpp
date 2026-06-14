#include "Core/NBGameState.h"
#include "GameFramework/PlayerState.h"
#include "Net/UnrealNetwork.h"

ANBGameState::ANBGameState()
{
	bReplicates = true;
}

void ANBGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ANBGameState, Phase);
	DOREPLIFETIME(ANBGameState, Winner);
}

void ANBGameState::ServerSetPhase(ENBGamePhase NewPhase)
{
	if (!HasAuthority()) return;
	Phase = NewPhase;
}

void ANBGameState::ServerSetWinner(APlayerState* InWinner)
{
	if (!HasAuthority()) return;
	Winner = InWinner;
}

void ANBGameState::MulticastBroadcastChat_Implementation(const FString& Who, const FString& Msg)
{
	OnChatReceived.Broadcast(Who, Msg);
}

void ANBGameState::MulticastAnnounceResult_Implementation(const FString& Message)
{
	OnAnnounce.Broadcast(Message);
}

void ANBGameState::MulticastOnGameReset_Implementation()
{
	OnGameReset.Broadcast();
}
