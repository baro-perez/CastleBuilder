#include "MapSelectController.h"

void MapSelectController::UpdateImpl(float dTime, bool inputBlockedByUi)
{
	// Grid overlay
	if (input.KeyPressed(SDL_SCANCODE_G))
	{
		showGridLines = !showGridLines;
	}

	SDL_FPoint worldPos = camera.ScreenToWorld(input.MousePos());
	hasGridHover = grid.WorldToGrid(worldPos, gridHoverX, gridHoverY);
	hasGridHover &= grid.InBounds(gridHoverX, gridHoverY);
}

void MapSelectController::DrawImpl(Renderer& renderer)
{
	grid.Draw(renderer, camera, showGridLines, hasGridHover, gridHoverX, gridHoverY,
		mapConfig.grid.fillColor, mapConfig.grid.linesColor);
}
