#include "MapSelectController.h"
#include <Window/BaseWindow.h>
#include <UI/ModalWindow.h>
#include <Window/BuildingInfoWindowContent.h>
#include <Utils.h>

void MapSelectController::UpdateImpl(float dTime, bool inputBlockedByUi)
{
	if (inputBlockedByUi)
	{
		return;
	}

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
				OnBuildingClicked();
				hoverBuildingView = nullptr;
			}
			else
			{
				hoverBuildingView->SetHighlighted(true);
			}
		}
	}
}

void MapSelectController::OnBuildingClicked()
{
	auto& building = hoverBuildingView->GetBuilding();

	ModalWindow<BaseWindow>* modal = nullptr;
	controllerModeSwitch.SwitchMode(ControllerModeSwitch::Mode::Popup);

	auto* buildingContent = hud.AddModal<BuildingInfoWindowContent>(
		building.GetConfig().name,
		SDL_FPoint{ 400, 400 }, modal,
		building, gameState, 
		hud.GetAssetsManager());

	auto* window = modal->GetChild();
	window->size.y = buildingContent->size.y +
		window->GetContainer()->offsetBegin.y + window->GetContainer()->offsetEnd.y;
	window->onClose =
		[&, modal]
		{
			lateUpdate.Add([&, modal] { hud.RemoveModal(modal); });
			controllerModeSwitch.SwitchMode(ControllerModeSwitch::Mode::Normal);
		};

	buildingContent->onClose = window->onClose;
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
