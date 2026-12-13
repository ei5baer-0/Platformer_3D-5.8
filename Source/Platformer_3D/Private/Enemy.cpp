#include "Enemy.h"
#include "Components/SplineComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "PlatformerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"

AEnemy::AEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Path = CreateDefaultSubobject<USplineComponent>(TEXT("Path"));
	Path->SetupAttachment(Root);
	Path->SetClosedLoop(true);

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->SetupAttachment(Root);
	Collision->SetSphereRadius(60.f);
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Collision);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AEnemy::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	Distance = 0.f;
	UpdateBodyTransform();
}

void AEnemy::BeginPlay()
{
	Super::BeginPlay();

	Path->SetClosedLoop(true);

	Collision->OnComponentBeginOverlap.AddDynamic(this, &AEnemy::OnOverlap);
}

void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const float Length = Path->GetSplineLength();
	if (Length <= 0.f)
	{
		return;
	}

	Distance = FMath::Fmod(Distance + Speed * DeltaTime, Length);
	if (Distance < 0.f)
	{
		Distance += Length;
	}

	UpdateBodyTransform();
}

void AEnemy::UpdateBodyTransform()
{
	const FVector Location = Path->GetLocationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World);
	Collision->SetWorldLocation(Location);

	if (bFaceMoveDirection)
	{
		FRotator Rotation = Path->GetRotationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World);
		if (Speed < 0.f)
		{
			Rotation.Yaw += 180.f;
		}
		Rotation.Pitch = 0.f;
		Rotation.Roll = 0.f;
		Collision->SetWorldRotation(Rotation);
	}
}

void AEnemy::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bIsDead)
	{
		return;
	}

	APlatformerCharacter* Character = Cast<APlatformerCharacter>(OtherActor);
	if (!Character)
	{
		return;
	}

	const float FeetZ = Character->GetActorLocation().Z - Character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const float EnemyZ = Collision->GetComponentLocation().Z;

	const bool bFalling = Character->GetVelocity().Z < 0.f;
	const bool bAbove = FeetZ > EnemyZ;

	if (bFalling && bAbove)
	{
		Stomp(Character);
	}
	else
	{
		Character->Die();
	}
}

void AEnemy::Stomp(ACharacter* Stomper)
{
	bIsDead = true;

	Stomper->LaunchCharacter(FVector(0.f, 0.f, BounceStrength), false, true);

	SetActorTickEnabled(false);
	Collision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetRelativeScale3D(FVector(1.3f, 1.3f, 0.2f));

	SetLifeSpan(0.5f);
}