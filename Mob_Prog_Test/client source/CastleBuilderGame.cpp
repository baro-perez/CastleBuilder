#include "CastleBuilderGame.h"
#include <Hud/HudConsts.h>
#include <Config/Catalog.h>
#include <View/CameraController.h>
#include <View/MapSelectController.h>
#include <View/GhostController.h>
#include <UI/ModalWindow.h>
#include <Window/BaseWindow.h>
#include <Window/ShopWindowContent.h>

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
	catalog(Catalog::Load(assetsDir + "config/catalog.xml")),
	persistenceManager(gameState, catalog, "save.xml")
{
	map = std::make_unique<Map>(renderer, camera, mapConfig, assetsDir, gameState);
	hud = std::make_unique<Hud>(renderer, assetsDir, userProfile);

	hud->onZoomIn = [&] { camera.ZoomIn(); };
	hud->onZoomOut = [&] { camera.ZoomOut(); };

	// Setup controllers

	auto cameraController = std::make_unique<CameraController>(
		renderer, input, camera, mapConfig);

	auto mapSelectController = std::make_unique<MapSelectController>(
		input, *map, camera, *hud, gameState, lateUpdate, modeSwitch);
	auto* mapSelectControllerPtr = mapSelectController.get();
	hud->onToggleGrid = [&, mapSelectControllerPtr] { mapSelectControllerPtr->ToggleGrid(); };

	auto ghostController = std::make_unique<GhostController>(
		input, camera, map->GetGrid(), mapConfig);
	ghostControllerPtr = ghostController.get();

	controllers.push_back(std::move(cameraController));
	controllers.push_back(std::move(mapSelectController));
	controllers.push_back(std::move(ghostController));

	persistenceManager.ReloadFromFile();

	hud->onShop = std::bind(&CastleBuilderGame::OpenShop, this);

	modeSwitch.Init(mapSelectControllerPtr, ghostControllerPtr);
}

void CastleBuilderGame::Update(float dTime)
{
	gameState.Update(dTime);
	auto inputBlocked = hud->Update(dTime, input, renderer.OutputSize());

	for (auto& controller : controllers)
	{
		controller->Update(dTime, inputBlocked);
	}

	lateUpdate.Consume();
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

void CastleBuilderGame::OpenShop()
{
	ModalWindow<BaseWindow>* modal = nullptr;
	modeSwitch.SwitchMode(ControllerModeSwitch::Mode::Popup);

	auto* content = hud->AddModal<ShopWindowContent>(
		"Shop",
		SDL_FPoint{ 600, 400 }, modal,
		// ShopWindowContent constructor args
		catalog, gameState, hud->GetAssetsManager());

	auto* window = modal->GetChild();

	window->onClose =
		[&, modal]
		{
			lateUpdate.Add([&, modal] { hud->RemoveModal(modal); });
			modeSwitch.SwitchMode(ControllerModeSwitch::Mode::Normal);
		};

	content->onBuy = [&, modal](BuildingDefPtr buildingDef)
		{
			lateUpdate.Add([&, modal] { hud->RemoveModal(modal); });
			modeSwitch.SwitchMode(ControllerModeSwitch::Mode::Ghost);
			ghostControllerPtr->StartGhost(
				renderer.LoadTextureOrPlaceholder(
					assetsDir + "img/" + buildingDef->image,
					(int)mapConfig.grid.tileWidth,
					(int)mapConfig.grid.tileWidth),
				[&, buildingDef] (int x, int y)
				{
					gameState.CreateBuilding(x, y, buildingDef);
					modeSwitch.SwitchMode(ControllerModeSwitch::Mode::Normal);
				},
				[&] (int x, int y) { return gameState.CanPlaceAtLocation(x, y); }
			);
		};
}
