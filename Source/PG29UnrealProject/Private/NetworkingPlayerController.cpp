// Copyright VFS 2026 - Tyler


#include "NetworkingPlayerController.h"
#include "NetworkingCameraManager.h"

ANetworkingPlayerController::ANetworkingPlayerController()
{
	PlayerCameraManagerClass = ANetworkingCameraManager::StaticClass();
}
