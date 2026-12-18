#pragma once
#include "CoinsWidget.h"
#include <UI/Image.h>
#include "HudConsts.h"
#include <UI/Label.h>

CoinsWidget::CoinsWidget(const UserProfile& userProfile, UiAssetsManager& assetsManager)
	: userProfile(userProfile)
{
	Build(assetsManager);
}

bool CoinsWidget::Update(float dTime, const Input& input, bool inputBlocked)
{
	bool result = Panel::Update(dTime, input, inputBlocked);
	if (label)
	{
		label->SetText(std::to_string(userProfile.GetCoins()));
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
	label->shadow = true;
	label->color = HudColors::HudText;
	label->hAlign = HAlign::Left;
	label->vAlign = VAlign::Center;
	label->offsetBegin = { iconSize, 0 };
	label->offsetEnd = { 0, 0 };
}
