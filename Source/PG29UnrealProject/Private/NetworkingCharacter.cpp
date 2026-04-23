// Copyright VFS 2026 - Tyler


#include "NetworkingCharacter.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "Engine.h"
#include  "NetworkingBullet.h"
#include "EnhancedInputComponent.h"
#include "HealthComponent.h"

void ANetworkingCharacter::OnPossessed_Client_Implementation(AController* NewController)
{
	if (APlayerController* NewPlayerController = Cast<APlayerController>(NewController))
	{
		if (ULocalPlayer* LocalPlayer = NewPlayerController->GetLocalPlayer())
		if (UEnhancedInputLocalPlayerSubsystem* EnhancedInputSubsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
		{
			EnhancedInputSubsystem->AddMappingContext(DefaultMappingContext.Get(), 0);
		}
	}
}

// Sets default values
ANetworkingCharacter::ANetworkingCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("Health Component"));

}

FTransform ANetworkingCharacter::GetBulletSpawnTransform_Implementation() const
{
	return FTransform::Identity;
	
}

void ANetworkingCharacter::Shoot_Server_Implementation()
{
	if (UWorld* World = GetWorld())
	{
		if (BulletClassToSpawn)
		{
			const FTransform BulletSpawnTransform = GetBulletSpawnTransform();
			
			FActorSpawnParameters SpawnParams;
			SpawnParams.Instigator = this;
			SpawnParams.Owner = GetPlayerState();
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		
			World->SpawnActor<ANetworkingBullet>(BulletClassToSpawn, BulletSpawnTransform, SpawnParams);
		}
	}
}

// Called when the game starts or when spawned
void ANetworkingCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ANetworkingCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	OnPossessed_Client(NewController);
}

// Called every frame
void ANetworkingCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ANetworkingCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (PlayerInputComponent)
	{
		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
		{
			if (MovementInputAction)
			{
				EnhancedInputComponent->BindAction(MovementInputAction,ETriggerEvent::Triggered, this, &ANetworkingCharacter::OnMovementInputRecieved );
			}
			if (JumpInputAction)
			{
				EnhancedInputComponent->BindAction(JumpInputAction, ETriggerEvent::Triggered, this, &ANetworkingCharacter::OnJumpInputRecieved );
			}
			if (LookInputAction)
			{
				EnhancedInputComponent->BindAction(LookInputAction, ETriggerEvent::Triggered, this, &ANetworkingCharacter::OnLookInputRecieved );
			}
			if (FireSingleInputAction)
			{
				EnhancedInputComponent->BindAction(FireSingleInputAction, ETriggerEvent::Triggered, this, &ANetworkingCharacter::OnFireInputRecieved );
			}
			if (FireSingleInputAction)
			{
				EnhancedInputComponent->BindAction(FireSemiInputAction, ETriggerEvent::Triggered, this, &ANetworkingCharacter::OnFireInputRecieved );
			}
			if (FireAutoInputAction)
			{
				EnhancedInputComponent->BindAction(FireAutoInputAction, ETriggerEvent::Triggered, this, &ANetworkingCharacter::OnFireInputRecieved );
			}
		}
	}

}

void ANetworkingCharacter::OnMovementInputRecieved(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (Controller)
	{
		const FVector ForwardVector = GetActorForwardVector();
		const FVector RightVector = GetActorRightVector();
		
		AddMovementInput(ForwardVector, MovementVector.Y );
		AddMovementInput(RightVector, MovementVector.X );
	}
}

void ANetworkingCharacter::OnJumpInputRecieved(const FInputActionValue& Value)
{
	if (Controller)
	{
		Jump();
	}
}

void ANetworkingCharacter::OnLookInputRecieved(const FInputActionValue& Value)
{
	const FVector2D LookVectorLocation = Value.Get<FVector2D>();
	
	if (Controller)
	{
		AddControllerPitchInput(LookVectorLocation.Y);
		AddControllerYawInput(LookVectorLocation.X);
	}
	
	
	
}

void ANetworkingCharacter::OnFireInputRecieved(const FInputActionValue& Value)
{
	Shoot_Server();
}

