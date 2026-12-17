#include "FriendSlot.h"
#include "HudConsts.h"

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
	avatarBg->borderThickness = 1.0f;
	const float avatarSizeFactor = 0.33f;
	avatarBg->size = { FriendSlot::Size, FriendSlot::Size };

	avatar = avatarBg->Add<Image>();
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
	nameLabel->offsetBegin = { 0, FriendSlot::Size + 4 };

	levelLabel = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize));
	levelLabel->color = HudColors::HudText;
	levelLabel->hAlign = HAlign::Center;
	levelLabel->vAlign = VAlign::Top;
	levelLabel->offsetBegin = { 0, FontAssets::SmallSize + FriendSlot::Size + 6 };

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