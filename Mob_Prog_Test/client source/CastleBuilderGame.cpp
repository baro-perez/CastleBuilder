#include "CastleBuilderGame.h"

CastleBuilderGame::CastleBuilderGame(Renderer* r, Input* i)
{
	renderer = r;
	input = i;

	// Get assets dir
	char* baseDir = SDL_GetBasePath();
	assetsDir = baseDir ? baseDir : "./";
	SDL_free(baseDir);

	MapConfig cfg = MapConfig::Load(assetsDir + "data/map.xml");
	map = std::make_unique<Map>(renderer, cfg, assetsDir);
}

void CastleBuilderGame::Update()
{
	map->Update(*input, renderer->OutputSize());
}

void CastleBuilderGame::Render()
{
	map->Draw(renderer);
}
