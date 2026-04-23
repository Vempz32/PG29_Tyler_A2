// Copyright VFS 2026 - Tyler

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "NetworkingCharacter.generated.h"

class ANetworkingBullet;
class UInputMappingContext;
class UInputAction;
class UHealthComponent;

UCLASS()
class PG29UNREALPROJECT_API ANetworkingCharacter : public ACharacter
{
	GENERATED_BODY()
	
	

public:
	// Sets default values for this character's properties
	ANetworkingCharacter();
	UFUNCTION(Client, Reliable)
	void OnPossessed_Client(AController* NewController);
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Shoot_Server(); 
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	TObjectPtr<UHealthComponent> HealthComponent;
	
	UFUNCTION(BlueprintNativeEvent)
	FTransform GetBulletSpawnTransform() const;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Shooting")
	TSubclassOf<ANetworkingBullet> BulletClassToSpawn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	const TObjectPtr<UInputMappingContext> DefaultMappingContext;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MovementInputAction;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> LookInputAction;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> JumpInputAction;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> FireSingleInputAction;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> FireSemiInputAction;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> FireAutoInputAction;
	
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void PossessedBy(AController* NewController) override;
	
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override; 
	
	void OnMovementInputRecieved(const FInputActionValue& Value);
	void OnJumpInputRecieved(const FInputActionValue& Value);
	void OnLookInputRecieved(const FInputActionValue& Value);
	void OnFireInputRecieved(const FInputActionValue& Value);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input


};
