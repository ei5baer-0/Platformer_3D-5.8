#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "PlatformerPlayerState.generated.h"

//Declare Event with Parameter
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCoinsChanged, int32, NewCoins);

UCLASS()
class PLATFORMER_3D_API APlatformerPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Coins")
	void AddCoins(int32 Amount);

	UFUNCTION(BlueprintPure, Category = "Coins")
	int32 GetCoins() const { return Coins; }

	//Allow Bueprints to subscribe to this Event 
	UPROPERTY(BlueprintAssignable, Category = "Coins")
	FOnCoinsChanged OnCoinsChanged;

private:
	int32 Coins = 0;
};
