#include "CastleBuilderGame.h"
#include <Hud/HudConsts.h>

CastleBuilderGame::CastleBuilderGame(
	Renderer& renderer, 
	Input& input,
	std::string assetsDir,
	const MapConfig& cfg) :
	renderer(renderer), input(input), assetsDir(assetsDir),
	userProfile(
		"Jacky",
		ImgAssets::Avatar,
		{
			// Friends
			{ { "Ann", ImgAssets::Avatar } },
			{ { "Bob", ImgAssets::Avatar } },
			{ { "Carl", ImgAssets::Avatar } },
			{ { "Diane", ImgAssets::Avatar } },
			{ { "Edd", ImgAssets::Avatar } },
			{ { "Fran", ImgAssets::Avatar } },
			{ { "Greg", ImgAssets::Avatar } },
			{ { "Harry", ImgAssets::Avatar } },
			{ { "Ian", ImgAssets::Avatar } },
			{ { "Jay", ImgAssets::Avatar } },
			{ { "Kevin", ImgAssets::Avatar } },
			{ { "Lou", ImgAssets::Avatar } },
		}
	)
{
	map = std::make_unique<Map>(renderer, cfg, assetsDir);
	hud = std::make_unique<Hud>(renderer, assetsDir,
		userProfile, gameState);

	hud->onZoomIn = [&] { map->GetCamera().ZoomIn(); };
	hud->onZoomOut = [&] { map->GetCamera().ZoomOut(); };
}

void CastleBuilderGame::Update()
{
	auto inputBlocked = hud->Update(input, renderer.OutputSize());
	map->Update(input, renderer.OutputSize(), inputBlocked);
}

void CastleBuilderGame::Render()
{
	map->Draw(renderer);
	hud->Draw(renderer);
}
