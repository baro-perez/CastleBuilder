#pragma once
#include "UserProfileWidget.h"
#include <cmath>
#include <UI/Label.h>
#include "HudConsts.h"
#include <UI/Image.h>
#include "CoinsWidget.h"

UserProfileWidget::UserProfileWidget(
	const UserProfile& userProfile,
	UiAssetsManager& assetsManager)
	: userProfile(userProfile)
{
	Build(assetsManager);
}

bool UserProfileWidget::Update(float dTime, const Input& input, bool inputBlocked)
{
	bool result = Panel::Update(dTime, input, inputBlocked);
	if (levelLabel)
	{
		levelLabel->SetText("Level " + std::to_string(userProfile.GetLevel()));
	}
	return result;
}

void UserProfileWidget::Build(UiAssetsManager& assetsManager)
{
	const int sep = 4;

	auto* avatarBg = Add<Panel>();
	avatarBg->hAlign = HAlign::Left;
	avatarBg->vAlign = VAlign::Top;
	avatarBg->borderThickness = 1.0f;
	const float avatarSizeFactor = 0.33f;
	avatarBg->size = { 215 * avatarSizeFactor, 215 * avatarSizeFactor };

	auto* avatar = avatarBg->Add<Image>();
	avatar->texture = assetsManager.LoadTexture(userProfile.GetAvatar());
	avatar->hAlign = HAlign::Left;
	avatar->vAlign = VAlign::Top;
	avatar->expandHeight = true;
	avatar->expandWidth = true;

	auto* label = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize),
		userProfile.GetName());
	label->shadow = true;
	label->color = HudColors::HudText;
	label->hAlign = HAlign::Left;
	label->vAlign = VAlign::Top;
	label->offsetBegin = { avatarBg->size.x + sep, 0 };

	levelLabel = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize),
		"Level ");
	levelLabel->shadow = true;
	levelLabel->color = HudColors::HudText;
	levelLabel->hAlign = HAlign::Left;
	levelLabel->vAlign = VAlign::Top;
	levelLabel->offsetBegin = { avatarBg->size.x + sep, levelLabel->size.y + sep };

	auto* coinsBg = Add<Panel>();
	coinsBg->hAlign = HAlign::Left;
	coinsBg->vAlign = VAlign::Top;
	coinsBg->offsetBegin = { avatarBg->size.x + sep, levelLabel->size.y + label->size.y + 2 * sep };
	coinsBg->size = { 40, avatarBg->size.y - levelLabel->size.y - label->size.y - 2 * sep };
	//coinsBg->color = Utils::Hex2SdlColor("#0070FF");

	auto* coinsWidget = coinsBg->Add<CoinsWidget>(userProfile, assetsManager);
	coinsWidget->hAlign = HAlign::Center;
	coinsWidget->vAlign = VAlign::Center;
	//coinsWidget->color = Utils::Hex2SdlColor("#FF70FF");
	coinsWidget->expandWidth = true;
	coinsWidget->expandHeight = true;

	size = { label->offsetBegin.x +
		std::max(label->size.x, coinsWidget->size.x),
		avatarBg->size.y };
}
