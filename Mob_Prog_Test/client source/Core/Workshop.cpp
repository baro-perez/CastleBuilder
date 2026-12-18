#include "Building.h"
#include "Workshop.h"
#include "GameState.h"
#include <cmath>

void Workshop::OnPlace(GameState& gameState)
{
	Building::OnPlace(gameState);
}

void Workshop::Update(GameState& gameState, float dTime)
{
	Building::Update(gameState, dTime);
	timeAccumulator += dTime;
	auto newCoinsF = timeAccumulator * config->coinsGen;
	auto newCoins = (int)std::floor(newCoinsF);
	timeAccumulator = newCoinsF - newCoins;

	gameState.GetUserProfile().GainCoins(newCoins);
}
