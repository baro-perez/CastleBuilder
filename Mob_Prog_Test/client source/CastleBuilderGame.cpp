#include "CastleBuilderGame.h"

CastleBuilderGame::CastleBuilderGame(
	Renderer& renderer, 
	Input& input,
	std::string assetsDir,
	const  MapConfig& cfg) :
	renderer(renderer), input(input), assetsDir(assetsDir)
{
	map = std::make_unique<Map>(renderer, cfg, assetsDir);
}

void CastleBuilderGame::Update()
{
	map->Update(input, renderer.OutputSize());
}

void CastleBuilderGame::Render()
{
	map->Draw(renderer);
}
