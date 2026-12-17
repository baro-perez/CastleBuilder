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

	label = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize));
	label->color = HudColors::HudText;
	label->hAlign = HAlign::Center;
	label->vAlign = VAlign::Top;
	label->offsetBegin = { 0, FriendSlot::Size + 4 };

	Set(nullptr);
}


void FriendSlot::Set(const FriendData* data)
{
	friendData = data;
	visible = data;

	if (data)
	{
		if (avatar)
		{
			avatar->texture = assetsManager.LoadTexture(data->GetAvatar());
		}

		if (label)
		{
			label->SetText(data->GetName());
		}
	}
}