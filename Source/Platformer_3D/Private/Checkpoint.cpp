#include "Checkpoint.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "PlatformerCharacter.h"
#include "PlatformerGameMode.h"

ACheckpoint::ACheckpoint()
{
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetBoxExtent(FVector(200.f, 200.f, 150.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->ShapeColor = FColor::Green;
	RootComponent = Trigger;

	for (int32 i = 0; i < 4; ++i)
	{
		const FName Name(*FString::Printf(TEXT("Spawn%d"), i + 1));

		UArrowComponent* Arrow = CreateDefaultSubobject<UArrowComponent>(Name);
		Arrow->SetupAttachment(Trigger);
		Arrow->SetRelativeLocation(FVector(0.f, -150.f + i * 100.f, 0.f));
		Arrow->ArrowColor = FColor::Green;

		SpawnPoints.Add(Arrow);
	}
}

void ACheckpoint::BeginPlay()
{
	Super::BeginPlay();
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ACheckpoint::OnOverlap);
}

FTransform ACheckpoint::GetSpawnTransform(int32 PlayerIndex) const
{
	if (SpawnPoints.IsValidIndex(PlayerIndex) && SpawnPoints[PlayerIndex])
	{
		const UArrowComponent* Point = SpawnPoints[PlayerIndex];
		// Nur Position + Drehung, OHNE Skalierung
		return FTransform(Point->GetComponentRotation(), Point->GetComponentLocation());
	}
	return FTransform(GetActorRotation(), GetActorLocation());
}

void ACheckpoint::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (bActivated)
	{
		return;
	}

	const APlatformerCharacter* Character = Cast<APlatformerCharacter>(OtherActor);
	if (!Character || Character->IsDead())
	{
		return;
	}

	bActivated = true;

	if (APlatformerGameMode* GM = GetWorld()->GetAuthGameMode<APlatformerGameMode>())
	{
		GM->CheckpointReached(this);
	}

	OnActivated();
}