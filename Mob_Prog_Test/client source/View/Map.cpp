#include "Map.h"
#include <Core/Building.h>
#include "BuildingView.h"

Map::Map(
	Renderer& renderer,
	const Camera& camera,
	const MapConfig& cfg,
	const std::string& assetsDir,
	GameState& gameState) :
	mapConfig(cfg), 
	grid(cfg), 
	camera(camera), 
	gameState(gameState),
	renderer(renderer),
	assetsDir(assetsDir)
{
	texture = renderer.LoadTextureOrPlaceholder(
		assetsDir + cfg.url, cfg.width, cfg.height);

	onPlacedBuildingSubs =
		gameState.OnPlacedBuilding.Subscribe(
			std::bind(&Map::OnBuildingPlaced, this,
				std::placeholders::_1,
				std::placeholders::_2,
				std::placeholders::_3));

	onDeletingBuildingSubs =
		gameState.OnDeletingBuilding.Subscribe(
			std::bind(&Map::OnBuildingDeleted, this,
				std::placeholders::_1,
				std::placeholders::_2,
				std::placeholders::_3));
}

Map::~Map()
{
	gameState.OnPlacedBuilding.Unsubscribe(onPlacedBuildingSubs);
	gameState.OnDeletingBuilding.Unsubscribe(onDeletingBuildingSubs);
}

void Map::DrawBg(Renderer& renderer)
{
	// Draw BG
	SDL_FPoint tl = camera.GetDisplacement();
	float z = camera.GetZoomFactor();
	SDL_FRect dst{ tl.x, tl.y, mapConfig.width * z, mapConfig.height * z };
	renderer.DrawTexture(texture.get(), dst);
}

void Map::DrawBuildings(Renderer& renderer)
{
	for (const auto& [pos, buildingView] : buildingViews)
	{
		buildingView->Draw(renderer);
	}
}

void Map::OnBuildingPlaced(int x, int y, const Building& building)
{
	buildingViews.emplace(
		std::make_pair(x, y),
		std::make_unique<BuildingView>(
			building, x, y, *this, renderer, camera, assetsDir));
}

void Map::OnBuildingDeleted(int x, int y, const Building& building)
{
	auto& it = buildingViews.find(std::make_pair(x, y));
	if (it != buildingViews.end())
	{
		buildingViews.erase(it);
	}
}
