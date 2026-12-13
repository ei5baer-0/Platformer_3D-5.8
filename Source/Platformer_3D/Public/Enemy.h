#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemy.generated.h"

class USplineComponent;
class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class PLATFORMER_3D_API AEnemy : public AActor
{
	GENERATED_BODY()

public:
	AEnemy();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(VisibleAnywhere, Category = "Enemy")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category = "Enemy")
	TObjectPtr<USplineComponent> Path;

	UPROPERTY(VisibleAnywhere, Category = "Enemy")
	TObjectPtr<USphereComponent> Collision;

	UPROPERTY(VisibleAnywhere, Category = "Enemy")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(EditAnywhere, Category = "Enemy|Path")
	float Speed = 300.f;

	UPROPERTY(EditAnywhere, Category = "Enemy|Path")
	bool bFaceMoveDirection = true;

	UPROPERTY(EditAnywhere, Category = "Enemy|Stomp")
	float BounceStrength = 900.f;

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	float Distance = 0.f;

	void UpdateBodyTransform();

	bool bIsDead = false;

	void Stomp(ACharacter* Stomper);
};