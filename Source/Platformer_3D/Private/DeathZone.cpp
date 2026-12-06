#include "DeathZone.h"
#include "Components/BoxComponent.h"
#include "PlatformerCharacter.h"

ADeathZone::ADeathZone()
{
	PrimaryActorTick.bCanEverTick = false;

	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("DeathBox"));
	Box->SetBoxExtent(FVector(1000.f, 1000.f, 50.f));
	Box->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Box->ShapeColor = FColor::Red;
	RootComponent = Box;
}

void ADeathZone::BeginPlay()
{
	Super::BeginPlay();
	Box->OnComponentBeginOverlap.AddDynamic(this, &ADeathZone::OnOverlap);
}

void ADeathZone::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (APlatformerCharacter* Character = Cast<APlatformerCharacter>(OtherActor))
	{
		Character->Die();
	}
}

