#include "PlatformerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "PlatformerGameMode.h"
#include "Kismet/GameplayStatics.h"

APlatformerCharacter::APlatformerCharacter()
{
	PrimaryActorTick.bCanEverTick =	true;

	//Disable Stick Camera Movement
	bUseControllerRotationPitch =	false;
	bUseControllerRotationYaw =		false;
	bUseControllerRotationRoll =	false;
	GetCharacterMovement()-> bOrientRotationToMovement = true;
	GetCharacterMovement()-> RotationRate = FRotator(0.f, 720.f, 0.f);

	//Create SpringArm
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->SetRelativeRotation(FRotator(-30.f, -45.f, 0.f));			//Pitch, Yaw, Roll
	SpringArm->bInheritPitch =		false;
	SpringArm->bInheritYaw =		false;
	SpringArm->bInheritRoll =		false;
	SpringArm->TargetArmLength =	1000.f;
	SpringArm->bDoCollisionTest =	false;
	SpringArm->bEnableCameraLag =	true;

	//Create Camera
	MainCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("MainCamera"));
	//Set Camera to End of Spring Arm
	MainCamera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

}

void APlatformerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (APlayerController* PC = Cast<APlayerController>(NewController))
	{
		if (UEnhancedInputLocalPlayerSubsystem* EILPC = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			EILPC->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

// Called every frame
void APlatformerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const bool bFalling = GetVelocity().Z < 0.f;
	//Select Float (? A : B)
	GetCharacterMovement()->GravityScale = bFalling ? FallingGravity : NormalGravity;

	UpdateCameraZoom(DeltaTime);

}

void APlatformerCharacter::BeginPlay()
{
	Super::BeginPlay();

	BaseArmLength = SpringArm->TargetArmLength;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

// Called to bind functionality to input
void APlatformerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EIC->BindAction(MoveAction,		ETriggerEvent::Triggered,	this, &APlatformerCharacter::Move);
		EIC->BindAction(SprintAction,	ETriggerEvent::Started,		this, &APlatformerCharacter::StartSprint);
		EIC->BindAction(SprintAction,	ETriggerEvent::Completed,	this, &APlatformerCharacter::StopSprint);
		EIC->BindAction(JumpAction,		ETriggerEvent::Started,		this, &ACharacter::Jump);
		EIC->BindAction(JumpAction,		ETriggerEvent::Completed,	this, &ACharacter::StopJumping);
		EIC->BindAction(PauseAction,	ETriggerEvent::Started,		this, &APlatformerCharacter::OnPausePressed);
	}
}

void APlatformerCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Input = Value.Get<FVector2D>();

	//Only use Yaw axis of the camera
	const FRotator YawRotation(0.f, MainCamera->GetComponentRotation().Yaw, 0.f);
	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector Right =	FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward,	Input.Y);			//Stick up-down
	AddMovementInput(Right,		Input.X);			//Stick left-right
}

void APlatformerCharacter::OnPausePressed()
{
	if (APlatformerGameMode* GM = GetWorld()->GetAuthGameMode<APlatformerGameMode>())
	{
		GM->TogglePause(Cast<APlayerController>(GetController()));
	}
}

void APlatformerCharacter::UpdateCameraZoom(float DeltaTime)
{
	const APlayerController* MainPC = UGameplayStatics::GetPlayerController(this, 0);
	if (!MainPC || MainPC->GetViewTarget() != this)
	{
		return;
	}

	float MaxDistance = 0.f;
	
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		const APlayerController* PC = It->Get();
		const APlatformerCharacter* Other = Cast<APlatformerCharacter>(PC ? PC->GetPawn() : nullptr);

		if (Other && Other != this && !Other->IsDead())
		{
			const float Distance = FVector::Dist(GetActorLocation(), Other->GetActorLocation());
			MaxDistance = FMath::Max(MaxDistance, Distance);
		}
	}

	const float ExtraDistance	= FMath::Max(0.f, MaxDistance - ZoomStartDistance);
	const float TargetLength	= FMath::Clamp(BaseArmLength + ExtraDistance * ZoomFactor, BaseArmLength, MaxArmLength);

	SpringArm->TargetArmLength = FMath::FInterpTo(SpringArm->TargetArmLength, TargetLength, DeltaTime, ZoomSpeed);
}

void APlatformerCharacter::Die()
{
	if (bIsDead)
	{
		return;
	}

	bIsDead = true;

	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		DisableInput(PC);
	}

	if (APlatformerGameMode* GM = GetWorld()->GetAuthGameMode<APlatformerGameMode>())
	{
		GM->PlayerDied(this);
	}
}

void APlatformerCharacter::FellOutOfWorld(const UDamageType& DmgType)
{
	Die();
}

void APlatformerCharacter::StartSprint()
{
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void APlatformerCharacter::StopSprint()
{
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}
