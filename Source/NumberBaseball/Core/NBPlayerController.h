#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NBPlayerController.generated.h"

// UMG 입력을 서버로 올리고, 본인 전용 안내를 받는 멀티 입출력 게이트웨이
UCLASS()
class NUMBERBASEBALL_API ANBPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	// 위젯에서 호출하는 진입점 (로컬 → Server RPC로 전달)
	UFUNCTION(BlueprintCallable, Category = "NB")
	void SubmitGuess(const FString& Input);

	UFUNCTION(BlueprintCallable, Category = "NB")
	void SendChat(const FString& Msg);

protected:
	// 클라 입력 → 서버. 판정은 서버 권위이므로 Server RPC + 검증
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerSubmitGuess(const FString& Input);

	UFUNCTION(Server, Reliable)
	void ServerSendChat(const FString& Msg);

	// 잘못된 입력 등 해당 클라에게만 안내 (기회 미차감)
	UFUNCTION(Client, Reliable)
	void ClientNotify(const FString& Message);
};
