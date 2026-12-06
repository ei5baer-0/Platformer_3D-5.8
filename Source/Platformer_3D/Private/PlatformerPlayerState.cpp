#include "PlatformerPlayerState.h"

void APlatformerPlayerState::AddCoins(int32 Amount)
{
	Coins += Amount;
	OnCoinsChanged.Broadcast(Coins);
}