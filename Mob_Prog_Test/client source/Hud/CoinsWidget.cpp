#pragma once
#include "CoinsWidget.h"
#include <UI/Image.h>
#include "HudConsts.h"
#include <UI/Label.h>

CoinsWidget::CoinsWidget(const GameState& gameState, UiAssetsManager& assetsManager)
	: gameState(gameState)
{
	Build(assetsManager);
}

bool CoinsWidget::Update(const Input& input)
{
	bool result = Panel::Update(input);
	if (label)
	{
		label->SetText(std::to_string(gameState.GetCoins()));
	}
	return result;
}

void CoinsWidget::Build(UiAssetsManager& assetsManager)
{
	const int iconSize = 32;
	size.x = 40;

	auto* icon = Add<Image>();
	icon->texture = assetsManager.LoadTexture(ImgAssets::Coin);
	icon->hAlign = HAlign::Center;
	icon->vAlign = VAlign::Top;
	icon->size = { iconSize, iconSize };

	label = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize),
		"999");
	label->color = HudColors::HudText;
	label->hAlign = HAlign::Center;
	label->vAlign = VAlign::Top;
	label->offsetBegin = { 0, iconSize };
	label->offsetEnd = { 0, 0 };
}
