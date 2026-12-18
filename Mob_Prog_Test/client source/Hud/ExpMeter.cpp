#include "ExpMeter.h"
#include <Core/GameConstants.h>
#include <Utils.h>
#include "HudConsts.h"

ExpMeter::ExpMeter(const UserProfile& userProfile, UiAssetsManager& assetsManager)
	: userProfile(userProfile)
{
	Build(assetsManager);
}

void ExpMeter::Build(UiAssetsManager& assetsManager)
{
	progressBar = Add<ProgressBar>();
	progressBar->hAlign = HAlign::Center;
	progressBar->vAlign = VAlign::Top;
	progressBar->fillColor = HudColors::ExpColor;
	progressBar->backColor = HudColors::ProgressBarBg;
	progressBar->expandWidth = true;
	progressBar->expandHeight = true;
}

bool ExpMeter::Update(float dTime, const Input& input, bool inputBlocked)
{
	bool result = Panel::Update(dTime, input, inputBlocked);
	if (progressBar)
	{
		int exp = userProfile.GetExp();
		progressBar->SetValue(exp / (float)GameConstants::MaxExp);
	}

	return result;
}