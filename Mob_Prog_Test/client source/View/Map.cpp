#include "Map.h"

Map::Map(Renderer& renderer, const MapConfig& cfg, const std::string& assetsDir) : 
	cfg(cfg), camera(cfg.camera.zoomLevels), grid(cfg)
{
	texture = renderer.LoadTextureOrPlaceholder(
		assetsDir + cfg.url, cfg.width, cfg.height);
	camera.SetWorldSize((float)cfg.width, (float)cfg.height);

	auto viewSize = renderer.OutputSize();
	camera.SetViewSize(viewSize.x, viewSize.y);
	camera.SetZoomIndex(cfg.camera.initialZoomLevel);

	// Center camera
	camera.CenterOnWorld(
		cfg.width * 0.5f + cfg.grid.offsetX,
		cfg.height * 0.5f + cfg.grid.offsetY);
}

void Map::Update(float dTime, const Input& input, SDL_Point viewSize, bool inputBlocked)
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
	{
		camera.ZoomIn();
	}

	if (input.Wheel() < 0 || input.KeyPressed(SDL_SCANCODE_MINUS) || input.KeyPressed(SDL_SCANCODE_KP_MINUS))
	{
		camera.ZoomOut();
	}

	SDL_FPoint world = camera.ScreenToWorld(input.MousePos());

	// Grid overlay
	if (input.KeyPressed(SDL_SCANCODE_G))
	{
		showGridLines = !showGridLines;
	}

	hasGridHover = grid.WorldToGrid(world, gridHoverX, gridHoverY);
}

void Map::Draw(Renderer& renderer)
{
	// Draw BG
	SDL_FPoint tl = camera.WorldToScreen({ 0.0f, 0.0f });
	float z = camera.GetZoomFactor();
	SDL_FRect dst{ tl.x, tl.y, cfg.width * z, cfg.height * z };
	renderer.DrawTexture(texture.get(), dst);

	// Draw grid
	grid.Draw(renderer, camera, showGridLines, hasGridHover, gridHoverX, gridHoverY,
		cfg.grid.fillColor, cfg.grid.linesColor);
}
