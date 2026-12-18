#include "MapSelectController.h"

void MapSelectController::UpdateImpl(float dTime, bool inputBlockedByUi)
{
	// Grid overlay
	if (input.KeyPressed(SDL_SCANCODE_G))
	{
		showGridLines = !showGridLines;
	}

	auto& grid = map.GetGrid();

	SDL_FPoint worldPos = camera.ScreenToWorld(input.MousePos());
	hasGridHover = grid.WorldToGrid(worldPos, gridHoverX, gridHoverY);
	hasGridHover &= grid.InBounds(gridHoverX, gridHoverY);
}

void MapSelectController::DrawImpl(Renderer& renderer)
{
	auto& grid = map.GetGrid();
	auto& mapConfig = map.GetConfig();

	grid.Draw(renderer, camera, showGridLines, hasGridHover, gridHoverX, gridHoverY,
		mapConfig.grid.fillColor, mapConfig.grid.linesColor);
}
