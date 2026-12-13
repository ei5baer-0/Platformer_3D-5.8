#include "PlatformerGameMode.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "Blueprint/UserWidget.h"
#include "PlatformerCharacter.h"
#include "TimerManager.h"
#include "Checkpoint.h"

void APlatformerGameMode::BeginPlay()
{
	Super::BeginPlay();
	for (int32 Index = 1; Index < NumPlayers; ++Index)
	{
		if (!UGameplayStatics::GetPlayerController(this, Index))
		{
			UGameplayStatics::CreatePlayer(this, Index, true);
		}
	}

	GetWorldTimerManager().SetTimer(CameraCheckTimer, this, &APlatformerGameMode::UpdateCamera, 0.2f, true);
}

bool APlatformerGameMode::ShouldSpawnAtStartSpot(AController* Player)
{
	return false;
}

AActor* APlatformerGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	APlayerController* PC = Cast<APlayerController>(Player);
	const int32 PlayerNumber = UGameplayStatics::GetPlayerControllerID(PC) + 1;

	if (PlayerNumber <= 0)
	{
		return Super::ChoosePlayerStart_Implementation(Player);
	}

	const FName WantedTag(*FString::FromInt(PlayerNumber));

	for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
	{
		if (It->PlayerStartTag == WantedTag)
		{
			return *It;
		}
	}

	//UE_LOG(LogTemp, Warning, TEXT("No PlayerStart found with Tag '%s'"), *WantedTag.ToString());
	return Super::ChoosePlayerStart_Implementation(Player);
}

void APlatformerGameMode::TogglePause(APlayerController* PC)
{
	if (PauseMenu)
	{
		ResumeGame();
		return;
	}

	if (!PC || !PauseMenuClass)
	{
		return;
	}

	PauseMenu = CreateWidget<UUserWidget>(PC, PauseMenuClass);
	PauseMenu->AddToViewport(10);
	PausingPlayer = PC;

	PC->SetInputMode(FInputModeGameAndUI());
	PC->SetShowMouseCursor(true);

	UGameplayStatics::SetGamePaused(this, true);
}

void APlatformerGameMode::ResumeGame()
{
	if (PauseMenu)
	{
		PauseMenu->RemoveFromParent();
		PauseMenu = nullptr;
	}

	if (PausingPlayer)
	{
		PausingPlayer->SetInputMode(FInputModeGameOnly());
		PausingPlayer->SetShowMouseCursor(false);
		PausingPlayer = nullptr;
	}

	UGameplayStatics::SetGamePaused(this, false);
}

void APlatformerGameMode::PlayerDied(APlatformerCharacter* DeadCharacter)
{
	if (!DeadCharacter)
	{
		return;
	}

	DeadCharacters.AddUnique(DeadCharacter);
	UpdateCamera();

	if (!IsAnyPlayerAlive()) {
		GetWorldTimerManager().SetTimer(RespawnTimer, this, &APlatformerGameMode::RespawnDeadPlayers, RespawnDelay, false);
	}
}

void APlatformerGameMode::UpdateCamera()
{
	APlayerController* MainPC = UGameplayStatics::GetPlayerController(this, 0);
	if (!MainPC)
	{
		return;
	}

	if (IsAlive(Cast<APawn>(MainPC->GetViewTarget())))
	{
		return;
	}

	if (IsAlive(MainPC->GetPawn()))
	{
		MainPC->SetViewTargetWithBlend(MainPC->GetPawn(), 0.5f);
		return;
	}

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APawn* Pawn = It->Get()->GetPawn();
		if (IsAlive(Pawn))
		{
			MainPC->SetViewTargetWithBlend(Pawn, 0.5f);
			return;
		}
	}
}

bool APlatformerGameMode::IsAnyPlayerAlive() const
{
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (IsAlive(It->Get()->GetPawn()))
		{
			return true;
		}
	}
	return false;
}

void APlatformerGameMode::RespawnDeadPlayers()
{
	APlayerController* MainPC = UGameplayStatics::GetPlayerController(this, 0);
	AActor* PreviousViewTarget = MainPC ? MainPC->GetViewTarget() : nullptr;

	for (APlatformerCharacter* Character : DeadCharacters)
	{
		if (!Character)
		{
			continue;
		}

		AController* Controller = Character->GetController();
		if (Controller)
		{
			Controller->UnPossess();
		}
		Character->Destroy();

		if (Controller)
		{
			if (ActiveCheckpoint)
			{
				const int32 Index = UGameplayStatics::GetPlayerControllerID(Cast<APlayerController>(Controller));
				RestartPlayerAtTransform(Controller, ActiveCheckpoint->GetSpawnTransform(Index));
			}
			else 
			{
				RestartPlayer(Controller);
			}
			
		}
	}
	DeadCharacters.Empty();
	if (MainPC && IsValid(PreviousViewTarget) && IsAlive(Cast<APawn>(PreviousViewTarget)))
	{
		MainPC->SetViewTarget(PreviousViewTarget);
	}
}

bool APlatformerGameMode::IsAlive(const APawn* Pawn)
{
	const APlatformerCharacter* Character = Cast<APlatformerCharacter>(Pawn);
	return Character && !Character->IsDead();
}

void APlatformerGameMode::CheckpointReached(ACheckpoint* Checkpoint)
{
	ActiveCheckpoint = Checkpoint;
	RespawnDeadPlayers();
}

void APlatformerGameMode::RestartLevel()
{
	ResumeGame();

	const FString LevelName = UGameplayStatics::GetCurrentLevelName(this, true);
	UGameplayStatics::OpenLevel(this, FName(*LevelName));
}