// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Checkpoint.generated.h"

class UBoxComponent;
class UArrowComponent;

UCLASS()
class PLATFORMER_3D_API ACheckpoint : public AActor
{
	GENERATED_BODY()
	
public:
	ACheckpoint();

	FTransform GetSpawnTransform(int32 PlayerIndex) const;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
	TObjectPtr<UBoxComponent> Trigger;

	UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
	TArray<TObjectPtr<UArrowComponent>> SpawnPoints;

	UFUNCTION(BlueprintImplementableEvent, Category = "Checkpoint")
	void OnActivated();

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:	
	bool bActivated = false;

};
