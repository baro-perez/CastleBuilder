#pragma once

#include <UI/Panel.h>
#include <Core/GameState.h>
#include <UI/UiAssetsManager.h>
#include <Core/Building.h>

class BuildingInfoWindowContent : public Panel
{
public:
	BuildingInfoWindowContent(
		const Building& building,
		int posX, int posY,
		GameState& gameState,
		UiAssetsManager& assetsManager);

private:
	const Building& building;
	int posX, posY;
	GameState& gameState;

	void Build(UiAssetsManager& assetsManager);
};