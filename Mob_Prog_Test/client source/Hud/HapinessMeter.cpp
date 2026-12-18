#pragma once

#include "HapinessMeter.h"
#include "HudConsts.h"
#include <Core/GameConstants.h>
#include <UI/Image.h>
#include <UI/Label.h>
#include <Utils.h>

HapinessMeter::HapinessMeter(const UserProfile& userProfile,
	UiAssetsManager& assetsManager)
	: userProfile(userProfile)
{
	Build(assetsManager);
}

bool HapinessMeter::Update(float dTime, const Input& input, bool inputBlocked)
{
	bool result = Panel::Update(dTime, input, inputBlocked);
	if (progressBar)
	{
		int hapiness = userProfile.GetHappiness();
		progressBar->SetValue(hapiness/ (float)GameConstants::MaxHappiness);

		// Set hapiness tier
		if (hapiness >= GameConstants::HappinessThreshold)
		{
			progressBar->fillColor = HudColors::HappyColor;
		}
		else if (hapiness >= GameConstants::SatisfiedThreshold)
		{
			progressBar->fillColor = HudColors::SatisfiedColor;
		}
		else if (hapiness >= GameConstants::UnsatisfiedThreshold)
		{
			progressBar->fillColor = HudColors::UnsatisfiedColor;
		}
		else
		{
			progressBar->fillColor = HudColors::UnhappyColor;
		}
	}

	return result;
}

void HapinessMeter::Build(UiAssetsManager& assetsManager)
{
	const int iconSize = 24;

	auto* icon = Add<Image>();
	icon->texture = assetsManager.LoadTexture(ImgAssets::Happiness);
	icon->hAlign = HAlign::Left;
	icon->vAlign = VAlign::Top;
	icon->size = { iconSize, iconSize };
	icon->offsetBegin = icon->offsetEnd = { 0, 0 };
	
	progressBar = Add<ProgressBar>();
	progressBar->hAlign = HAlign::Center;
	progressBar->vAlign = VAlign::Top;
	progressBar->fillColor = HudColors::HappyColor;
	progressBar->backColor = HudColors::ProgressBarBg;
	progressBar->expandWidth = true;
	progressBar->size = { 0, iconSize - 8 };
	progressBar->offsetBegin = { iconSize + 4 , 4 };
	progressBar->offsetEnd = { 0, 0 };

	auto* label = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize),
		"Happiness");
	label->shadow = true;
	label->color = HudColors::HudText;
	label->hAlign = HAlign::Center;
	label->vAlign = VAlign::Top;
	label->offsetBegin = {0, iconSize + 4 };
	label->offsetEnd = { 0, 8 };

}
