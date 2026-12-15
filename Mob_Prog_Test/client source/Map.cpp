#include "Map.h"
#include <cstdio>

Map::Map(Renderer* renderer, const MapConfig& cfg, const std::string& assetsDir) : cfg(cfg)
{
	texture = renderer->LoadTextureOrPlaceholder(assetsDir + cfg.url,
		cfg.width, cfg.height);
	camera.SetWorldSize((float)cfg.width, (float)cfg.height);
}

void Map::Update(const Input& input, SDL_Point viewSize)
{
	camera.SetViewSize((float)viewSize.x, (float)viewSize.y);

	// Pan: left-drag. A press that never moves past the drag threshold stays a
	// click, which later will be used for placing/selecting buildings.
	if (input.IsDragging() && input.ButtonDown(SDL_BUTTON_LEFT))
	{
		SDL_FPoint d = input.MouseDelta();
		camera.Pan(d.x, d.y);
	}

	// Zoom: mouse wheel or +/- keys.
	if (input.Wheel() > 0 || input.KeyPressed(SDL_SCANCODE_EQUALS) || input.KeyPressed(SDL_SCANCODE_KP_PLUS))
		camera.ZoomIn();
	if (input.Wheel() < 0 || input.KeyPressed(SDL_SCANCODE_MINUS) || input.KeyPressed(SDL_SCANCODE_KP_MINUS))
		camera.ZoomOut();
}

void Map::Draw(Renderer* renderer)
{
	SDL_FPoint tl = camera.WorldToScreen({ 0.0f, 0.0f });
	float z = camera.Zoom();
	SDL_FRect dst{ tl.x, tl.y, cfg.width * z, cfg.height * z };
	renderer->DrawTexture(texture.get(), dst);
}
