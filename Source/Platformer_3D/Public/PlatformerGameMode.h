#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PlatformerGameMode.generated.h"

class UUserWidget;
class APlatformerCharacter;
class ACheckpoint;

UCLASS()
class PLATFORMER_3D_API APlatformerGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	void PlayerDied(APlatformerCharacter* DeadCharacter);
	void CheckpointReached(ACheckpoint* Checkpoint);

	UPROPERTY(EditDefaultsOnly, Category = "Players", meta = (ClampMin = "1", ClampMax = "4"))
	int32 NumPlayers = 4;


	UFUNCTION(BlueprintCallable, Category = "Pause")
	void TogglePause(APlayerController* PC);

	UFUNCTION(BlueprintCallable, Category = "Pause")
	void ResumeGame();

	UFUNCTION(BlueprintCallable, Category = "Respawn")
	void RespawnDeadPlayers();

	UFUNCTION(BlueprintCallable, Category = "Pause")
	void RestartLevel();

protected:
	virtual void BeginPlay() override;
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
	virtual bool ShouldSpawnAtStartSpot(AController* Player) override;

	UPROPERTY(EditDefaultsOnly, Category = "Pause")
	TSubclassOf<UUserWidget> PauseMenuClass;

	UPROPERTY(EditDefaultsOnly, Category = "Respawn")
	float RespawnDelay = 2.f;

private:
	UPROPERTY()
	TObjectPtr<UUserWidget> PauseMenu;

	UPROPERTY()
	TObjectPtr<APlayerController> PausingPlayer;

	UPROPERTY()
	TArray<TObjectPtr<APlatformerCharacter>> DeadCharacters;

	UPROPERTY()
	TObjectPtr<ACheckpoint> ActiveCheckpoint;

	FTimerHandle RespawnTimer;
	FTimerHandle CameraCheckTimer;

	void UpdateCamera();
	bool IsAnyPlayerAlive() const;

	static bool IsAlive(const APawn* Pawn);
};
