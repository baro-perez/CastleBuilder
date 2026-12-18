#include "GhostController.h"

void GhostController::UpdateImpl(float dTime, bool inputBlockedByUi)
{
	if (ghostState == GhostState::None)
	{
		return;
	}

	if (inputBlockedByUi)
	{
		ghostState = GhostState::NoHover;
		return;
	}

	SDL_FPoint worldPos = camera.ScreenToWorld(input.MousePos());
	bool hasGridHover = grid.WorldToGrid(worldPos, gridHoverX, gridHoverY);
	hasGridHover &= grid.InBounds(gridHoverX, gridHoverY);

	if (!hasGridHover)
	{
		ghostState = GhostState::NoHover;
	}
	else
	{
		bool valid = validateGhost ? validateGhost(gridHoverX, gridHoverY) : true;
		if (!valid)
		{
			ghostState = GhostState::HoverInvalid;
		}
		else
		{
			ghostState = GhostState::HoverValid;
			if (input.Clicked(SDL_BUTTON_LEFT))
			{
				// Commit ghost
				std::function<void(int,int)> onCommit = onCommitGhost;
				ghostState = GhostState::None;
				ghostSprite = 0;
				validateGhost = 0;
				onCommitGhost = 0;

				if (onCommit)
				{
					onCommit(gridHoverX, gridHoverY);
				}
			}
		}
	}
}

void GhostController::DrawImpl(Renderer& renderer)
{
	if (ghostState == GhostState::None)
	{
		return;
	}

	bool hasGridHover = ghostState != GhostState::NoHover;
	auto fillColor = ghostState == GhostState::HoverValid ?
		mapConfig.grid.ghostValidFillColor : mapConfig.grid.ghostInvalidFillColor;

	grid.Draw(renderer, camera, true, hasGridHover, gridHoverX, gridHoverY,
		fillColor, mapConfig.grid.linesColor);

	auto worldPos = grid.GridToWorld(gridHoverX, gridHoverY);

	if (hasGridHover && ghostSprite)
	{
		// Draw sprite
		SDL_FPoint tl = camera.GetDisplacement();
		auto z = camera.GetZoomFactor();

		auto modColor = ghostState == GhostState::HoverValid ?
			SDL_Color{ 255, 255, 255, ghostAlpha } : 
			SDL_Color{ fillColor.r, fillColor.g, fillColor.b, ghostAlpha };

		renderer.DrawTexture(ghostSprite.get(),
			SDL_FRect {
				tl.x + (worldPos.x - ghostH *.5f) * z,
				tl.y + (worldPos.y - ghostW *.5f) * z,
				(float)ghostH * z,
				(float)ghostW * z},
				modColor);
	}
}
