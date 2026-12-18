#pragma once

#include <functional>
#include <UI/Panel.h>
#include <Core/GameState.h>
#include <UI/UiAssetsManager.h>
#include <Core/Building.h>

class BuildingInfoWindowContent : public Panel
{
public:
	BuildingInfoWindowContent(
		const Building& building,
		GameState& gameState,
		UiAssetsManager& assetsManager);

	std::function<void()> onClose;

private:
	const Building& building;
	GameState& gameState;

	void Build(UiAssetsManager& assetsManager);
};