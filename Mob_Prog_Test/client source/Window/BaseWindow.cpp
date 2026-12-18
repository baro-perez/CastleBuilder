#include "BaseWindow.h"
#include <algorithm>
#include <UI/Button.h>
#include <UI/Label.h>
#include <UI/Panel.h>
#include <Hud/HudConsts.h>

BaseWindow::BaseWindow(
	std::string name,
	SDL_FPoint size,
	Renderer& renderer,
	UiAssetsManager& assetsManager)
{
	Build(renderer, name, assetsManager, size);
}

void BaseWindow::Build(
	Renderer& renderer,
	std::string name,
	UiAssetsManager& assetsManager,
	SDL_FPoint s)
{
	borderThickness = HudColors::WindowBorderThick;
	borderColor = HudColors::WindowBorder;
	color = HudColors::WindowFill;
	hAlign = HAlign::Center;
	vAlign = VAlign::Center;
	size = s;
	offsetBegin = { 0, 0 };
	offsetEnd = { 0, 100 };

	auto * containerPanel = Add<Panel>();
	containerPanel->borderThickness = 0;
	containerPanel->borderColor = { 0, 0, 0, 0 };
	containerPanel->color = { 0, 128, 255, 0 };
	containerPanel->expandWidth = true;
	containerPanel->expandHeight = true;
	containerPanel->offsetEnd = { 8, 8 };
	container = containerPanel;
	
	// Close
	auto* closeButton = Add<Button>();
	closeButton->texture = assetsManager.LoadTexture(ImgAssets::Close);
	closeButton->hAlign = HAlign::Right;
	closeButton->vAlign = VAlign::Top;
	closeButton->size = { 32, 32 };
	closeButton->offsetBegin = { -12, -12 };
	closeButton->offsetEnd = { -12, -12 };
	closeButton->onClick = [&] { if (onClose) { onClose(); } };

	// Title
	auto* titlePanel = Add<Panel>();
	auto* title = titlePanel->Add<Label>(
		renderer,
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::LargeSize),
		name);
	title->shadow = true;
	title->offsetBegin = { 8, 4 };
	title->offsetEnd = { 50, 4 };
	title->color = HudColors::WindowTitle;

	titlePanel->borderThickness = HudColors::WindowBorderThick;
	titlePanel->borderColor = HudColors::WindowBorder;
	titlePanel->color = HudColors::WindowTitleFill;
	titlePanel->hAlign = HAlign::Left;
	titlePanel->vAlign = VAlign::Top;
	titlePanel->size = { 
		std::max(s.x * 0.25f, title->size.x + title->offsetBegin.x + title->offsetEnd.x),
		title->size.y + title->offsetBegin.y + title->offsetEnd.y
	};
	titlePanel->offsetBegin = {
		-20, 
		title->size.y * -0.75f + title->offsetBegin.y + title->offsetEnd.y
	};

	containerPanel->offsetBegin = {
		8, 
		titlePanel->size.y + titlePanel->borderThickness + titlePanel->offsetBegin.y + 4
	};
}