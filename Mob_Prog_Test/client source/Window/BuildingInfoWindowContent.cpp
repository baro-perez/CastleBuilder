#include "BuildingInfoWindowContent.h"

BuildingInfoWindowContent::BuildingInfoWindowContent(
	const Building& building,
	int posX,
	int posY,
	GameState& gameState,
	UiAssetsManager& assetsManager) :
	building(building),
	posX(posX),
	posY(posY),
	gameState(gameState)
{
	Build(assetsManager);
}

void BuildingInfoWindowContent::Build(UiAssetsManager& assetsManager)
{
}