// Copyright VFS 2026 - Tyler


#include "NetworkingGameSession.h"
#include "Logging/StructuredLog.h"
#include "GameFramework//GameMode.h"

DEFINE_LOG_CATEGORY(LogNetworkingGameSession)

FString ANetworkingGameSession::ApproveLogin(const FString& Options)
{
	const int32 MaxPlayerValue =  MaxPlayers;

	if (AGameModeBase* GameMode = GetWorld()->GetAuthGameMode())
	{
		UE_LOGFMT(LogNetworkingGameSession, Log, "Approving Login Request | CurrentPlayers = {CurrentPlayers} | MaxPlayer = {MaxPlayers}",
			("CurrentPlayers", GameMode->GetNumPlayers()),
			("MaxPlayers", MaxPlayerValue));

	}

	return Super::ApproveLogin(Options);
}


