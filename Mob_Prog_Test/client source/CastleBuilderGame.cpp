#include "CastleBuilderGame.h"
#include <Hud/HudConsts.h>
#include <Config/Catalog.h>

CastleBuilderGame::CastleBuilderGame(
	Renderer& renderer, 
	Input& input,
	std::string assetsDir,
	const MapConfig& mapConfig) :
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
	gameState(mapConfig, userProfile)
{
	auto catalog = Catalog::Load(assetsDir + "config/catalog.xml");

	map = std::make_unique<Map>(renderer, mapConfig, assetsDir);
	hud = std::make_unique<Hud>(renderer, assetsDir, userProfile);

	hud->onZoomIn = [&] { map->GetCamera().ZoomIn(); };
	hud->onZoomOut = [&] { map->GetCamera().ZoomOut(); };
}

void CastleBuilderGame::Update(float dTime)
{
	gameState.Update(dTime);
	auto inputBlocked = hud->Update(dTime, input, renderer.OutputSize());
	map->Update(dTime, input, renderer.OutputSize(), inputBlocked);
}

void CastleBuilderGame::Render()
{
	map->Draw(renderer);
	hud->Draw(renderer);
}
