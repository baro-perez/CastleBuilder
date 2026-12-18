#include "Building.h"
#include "Decoration.h"
#include "GameState.h"

void Decoration::OnPlace(GameState& gameState)
{
	Building::OnPlace(gameState);
	gameState.GetUserProfile().GainHappiness(config->hapiness);
}

void Decoration::OnDelete(GameState& gameState)
{
	Building::OnDelete(gameState);
	gameState.GetUserProfile().GainHappiness(-config->hapiness);
}
void Decoration::Update(GameState& gameState, float dTime)
{
}
