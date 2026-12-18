#pragma once
#include "GameInfrastructure/Camera.h"
#include "GameInfrastructure/Renderer.h"
#include <Config/MapConfig.h>
#include "Grid.h"
#include <Core/GameState.h>
#include <memory>
#include <map>

// forward declarations
class Building;
class BuildingView;

class Map
{
public:
	Map(
		Renderer& renderer, 
		const Camera& camera,
		const MapConfig& cfg,
		const std::string& assetsDir,
		GameState& gameState);
	~Map();
	void DrawBg(Renderer& renderer);
	void DrawBuildings(Renderer& renderer);

	inline const MapConfig& GetConfig() const { return mapConfig; }
	inline const Grid& GetGrid() const { return grid; }
	inline BuildingView* GetBuildingView(int x, int y) const
	{
		auto it = buildingViews.find(std::make_pair(x, y));
		return it == buildingViews.end() ? nullptr : it->second.get();
	}

private:
	MapConfig mapConfig;
	TexturePtr texture;
	const Camera& camera;
	Grid grid;
	GameState& gameState;
	Renderer& renderer;
	const std::string& assetsDir;

	EventSubscriptionId onPlacedBuildingSubs;
	EventSubscriptionId onDeletingBuildingSubs;
	std::map<std::pair<int, int>, std::unique_ptr<BuildingView>> buildingViews;

	void OnBuildingPlaced(int x, int y, const Building& building);
	void OnBuildingDeleted(int x, int y, const Building& building);
};
