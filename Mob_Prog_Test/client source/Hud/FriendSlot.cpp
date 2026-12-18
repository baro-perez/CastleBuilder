#include "FriendSlot.h"
#include "HudConsts.h"
#include <UI/Button.h>

FriendSlot::FriendSlot(UiAssetsManager& assetsManager) :
	assetsManager(assetsManager)
{
	Build();
}

void FriendSlot::Build()
{
	auto* avatarBg = Add<Panel>();
	avatarBg->hAlign = HAlign::Center;
	avatarBg->vAlign = VAlign::Top;
	avatarBg->color = { 0, 0, 0, 0 };
	avatarBg->borderThickness = 1.0f;
	avatarBg->offsetBegin = { 0, 8 };
	avatarBg->size = { FriendSlot::Size, FriendSlot::Size };

	avatar = avatarBg->Add<Button>();
	avatar->hAlign = HAlign::Center;
	avatar->vAlign = VAlign::Top;
	avatar->expandHeight = true;
	avatar->expandWidth = true;

	nameLabel = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize));
	nameLabel->color = HudColors::HudText;
	nameLabel->hAlign = HAlign::Center;
	nameLabel->vAlign = VAlign::Top;
	nameLabel->shadow = true;
	nameLabel->offsetBegin = { 0, FriendSlot::Size + 12 };

	levelLabel = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize));
	levelLabel->color = HudColors::HudText;
	levelLabel->shadow = true;
	levelLabel->hAlign = HAlign::Center;
	levelLabel->vAlign = VAlign::Top;
	levelLabel->offsetBegin = { 0, FontAssets::SmallSize + FriendSlot::Size + 14 };

	Set(nullptr);
}


void FriendSlot::Set(const FriendData* data)
{
	friendData = data;
	visible = data;

	if (!data)
	{
		return;
	}

	if (avatar)
	{
		avatar->texture = assetsManager.LoadTexture(data->GetAvatar());
	}

	if (nameLabel)
	{
		nameLabel->SetText(data->GetName());
	}

	if (levelLabel)
	{
		levelLabel->SetText(
			"Level " + std::to_string(data->GetLevel()));
	}
}