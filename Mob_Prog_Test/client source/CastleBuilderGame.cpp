#include "CastleBuilderGame.h"

CastleBuilderGame::CastleBuilderGame(
	Renderer& renderer, 
	Input& input,
	std::string assetsDir,
	const MapConfig& cfg) :
	renderer(renderer), input(input), assetsDir(assetsDir)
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
