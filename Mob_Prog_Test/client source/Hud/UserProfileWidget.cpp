#pragma once
#include "UserProfileWidget.h"
#include <cmath>
#include <UI/Label.h>
#include "HudConsts.h"
#include <UI/Image.h>
#include "CoinsWidget.h"

UserProfileWidget::UserProfileWidget(
	const UserProfile& userProfile,
	const GameState& gameState,
	UiAssetsManager& assetsManager)
	: userProfile(userProfile), gameState(gameState)
{
	Build(assetsManager);
}

void UserProfileWidget::Build(UiAssetsManager& assetsManager)
{
	const int sep = 4;

	auto* avatarBg = Add<Panel>();
	avatarBg->color = HudColors::HudText;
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
	label->color = HudColors::HudText;
	label->hAlign = HAlign::Left;
	label->vAlign = VAlign::Top;
	label->offsetBegin = { avatarBg->size.x + sep, 0};

	auto* coinsBg = Add<Panel>();
	coinsBg->hAlign = HAlign::Left;
	coinsBg->vAlign = VAlign::Top;
	coinsBg->offsetBegin = { avatarBg->size.x + sep, label->size.y + sep };
	coinsBg->size = { 40, avatarBg->size.y - label->size.y - sep };
	//coinsBg->color = Utils::Hex2SdlColor("#0070FF");

	const int coinsHeight = 50;
	auto* coinsWidget = coinsBg->Add<CoinsWidget>(gameState, assetsManager);
	coinsWidget->hAlign = HAlign::Center;
	coinsWidget->vAlign = VAlign::Middle;
	//coinsWidget->color = Utils::Hex2SdlColor("#FF70FF");
	coinsWidget->expandWidth = true;
	coinsWidget->expandHeight = true;

	size = { label->offsetBegin.x +
		std::max(label->size.x, coinsWidget->size.x),
		avatarBg->size.y };
}
