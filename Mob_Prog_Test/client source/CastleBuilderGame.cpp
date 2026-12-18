#include "CastleBuilderGame.h"
#include <Hud/HudConsts.h>
#include <Config/Catalog.h>
#include <View/CameraController.h>
#include <View/MapSelectController.h>
#include <View/GhostController.h>
#include <UI/ModalWindow.h>
#include <Window/BaseWindow.h>

CastleBuilderGame::CastleBuilderGame(
	Renderer& renderer, 
	Input& input,
	std::string assetsDir,
	MapConfig&& cfg) :
	mapConfig(std::move(cfg)),
	renderer(renderer),
	input(input),
	assetsDir(assetsDir),
	userProfile(
		"Jacky",
		ImgAssets::Avatar,
		{
			// Friends
			{ "Ann", ImgAssets::Avatar, 1 },
			{ "Bob", ImgAssets::Avatar, 2 },
			{ "Carl", ImgAssets::Avatar, 3 },
			{ "Diane", ImgAssets::Avatar, 4 },
			{ "Edd", ImgAssets::Avatar, 5 },
			{ "Fran", ImgAssets::Avatar, 6 },
			{ "Greg", ImgAssets::Avatar, 7 },
			{ "Harry", ImgAssets::Avatar, 8 },
			{ "Ian", ImgAssets::Avatar, 9 },
			{ "Jay", ImgAssets::Avatar, 10 },
			{ "Kevin", ImgAssets::Avatar, 11 },
			{ "Lou", ImgAssets::Avatar, 12 },
			{ "Moe", ImgAssets::Avatar, 13 },
		}
	),
	gameState(mapConfig, userProfile),
	camera(mapConfig.camera.zoomLevels),
	persistenceManager(gameState)
{
	auto catalog = Catalog::Load(assetsDir + "config/catalog.xml");

	map = std::make_unique<Map>(renderer, camera, mapConfig, assetsDir, gameState);
	hud = std::make_unique<Hud>(renderer, assetsDir, userProfile);

	hud->onZoomIn = [&] { camera.ZoomIn(); };
	hud->onZoomOut = [&] { camera.ZoomOut(); };

	// Setup controllers

	auto cameraController = std::make_unique<CameraController>(
		renderer, input, camera, mapConfig);
	auto* cameraControllerPtr = cameraController.get();

	auto mapSelectController = std::make_unique<MapSelectController>(
		input, *map, camera);
	auto* mapSelectControllerPtr = mapSelectController.get();
	hud->onToggleGrid = [&, mapSelectControllerPtr] { mapSelectControllerPtr->ToggleGrid(); };

	auto ghostController = std::make_unique<GhostController>(
		input, camera, map->GetGrid(), mapConfig);
	auto* ghostControllerPtr = ghostController.get();

	controllers.push_back(std::move(cameraController));
	controllers.push_back(std::move(mapSelectController));
	controllers.push_back(std::move(ghostController));

	persistenceManager.ReloadFromFile();
	gameState.CreateBuilding(0, 0, catalog.GetDecorations()[0]);
	gameState.CreateBuilding(9, 9, catalog.GetWorkshops()[1]);
	gameState.CreateBuilding(9, 10, catalog.GetWorkshops()[2]);
	gameState.CreateBuilding(10, 9, catalog.GetWorkshops()[3]);
	gameState.CreateBuilding(10, 10, catalog.GetWorkshops()[4]);

	auto* baseWindow = hud->GetRoot()->Add<ModalWindow<BaseWindow>>(
		"Test",
		SDL_FPoint {600, 400},
		renderer,
		hud->GetAssetsManager()
	);

	modeSwitch = std::make_unique<ControllerModeSwitch>(
		mapSelectControllerPtr, ghostControllerPtr);
}

void CastleBuilderGame::Update(float dTime)
{
	gameState.Update(dTime);
	auto inputBlocked = hud->Update(dTime, input, renderer.OutputSize());

	for (auto& controller : controllers)
	{
		controller->Update(dTime, inputBlocked);
	}
}

void CastleBuilderGame::Render()
{
	map->DrawBg(renderer);

	for (auto& controller : controllers)
	{
		controller->Draw(renderer);
	}

	map->DrawBuildings(renderer);
	hud->Draw(renderer);
}
