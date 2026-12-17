#include "Building.h"

void Building::OnPlace(GameState& gameState)
{
	gameState.GetUserProfile().GainExp(config->exp);
}