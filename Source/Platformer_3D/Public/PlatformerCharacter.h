#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PlatformerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

UCLASS()
class PLATFORMER_3D_API APlatformerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APlatformerCharacter();

	virtual void FellOutOfWorld(const UDamageType& DmgType) override;

	UFUNCTION(BlueprintCallable, Category = "Death")
	void Die();
	UFUNCTION(BlueprintPure, Category = "Death")
	bool IsDead() const { return bIsDead; }

protected:
	virtual void Tick(float DeltaTime) override;
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void Move(const FInputActionValue& Value);
	void StartSprint();
	void StopSprint();
	void OnPausePressed();
	void UpdateCameraZoom(float DeltaTime);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> MainCamera;


	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> PauseAction;


	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float NormalGravity = 2.f;

	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float FallingGravity = 3.f;

	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float WalkSpeed = 600.f;

	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float SprintSpeed = 1000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera|Zoom")
	float ZoomStartDistance = 600.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera|Zoom")
	float ZoomFactor = 1.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera|Zoom")
	float MaxArmLength = 2200.f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera|Zoom")
	float ZoomSpeed = 2.f;

private:
	float BaseArmLength = 0.f;
	bool bIsDead = false;
};
