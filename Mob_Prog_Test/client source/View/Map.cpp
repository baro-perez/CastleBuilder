#include "Map.h"

Map::Map(
	Renderer& renderer,
	const Camera& camera,
	const MapConfig& cfg,
	const std::string& assetsDir) : 
	mapConfig(cfg), grid(cfg), camera(camera)
{
	texture = renderer.LoadTextureOrPlaceholder(
		assetsDir + cfg.url, cfg.width, cfg.height);
}

void Map::Draw(Renderer& renderer)
{
	// Draw BG
	SDL_FPoint tl = camera.GetDisplacement();
	float z = camera.GetZoomFactor();
	SDL_FRect dst{ tl.x, tl.y, mapConfig.width * z, mapConfig.height * z };
	renderer.DrawTexture(texture.get(), dst);
}
