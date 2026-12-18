#include "MapSelectController.h"

void MapSelectController::UpdateImpl(float dTime, bool inputBlockedByUi)
{
	// Grid overlay
	if (input.KeyPressed(SDL_SCANCODE_G))
	{
		ToggleGrid();
	}

	auto& grid = map.GetGrid();

	SDL_FPoint worldPos = camera.ScreenToWorld(input.MousePos());
	hasGridHover = grid.WorldToGrid(worldPos, gridHoverX, gridHoverY);
	hasGridHover &= grid.InBounds(gridHoverX, gridHoverY);

	if (hoverBuildingView)
	{
		hoverBuildingView->SetHighlighted(false);
		hoverBuildingView = false;
	}

	if (hasGridHover)
	{
		hoverBuildingView = map.GetBuildingView(gridHoverX, gridHoverY);
		if (hoverBuildingView)
		{
			if (input.Clicked(SDL_BUTTON_LEFT))
			{
				hoverBuildingView = nullptr;
			}
			else
			{
				hoverBuildingView->SetHighlighted(true);
			}
		}
	}
}

void MapSelectController::ToggleGrid()
{
	showGridLines = !showGridLines;
}

void MapSelectController::DrawImpl(Renderer& renderer)
{
	auto& grid = map.GetGrid();
	auto& mapConfig = map.GetConfig();

	grid.Draw(renderer, camera, showGridLines, hasGridHover, gridHoverX, gridHoverY,
		mapConfig.grid.fillColor, mapConfig.grid.linesColor);
}

void MapSelectController::SetEnabled(bool e)
{
	IGameController::SetEnabled(e);
	if (!e && hoverBuildingView)
	{
		hoverBuildingView->SetHighlighted(false);
		hoverBuildingView = false;
	}
}
