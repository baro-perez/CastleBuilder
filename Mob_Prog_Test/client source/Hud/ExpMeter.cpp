#include "ExpMeter.h"
#include <Core/GameConstants.h>
#include <Utils.h>
#include "HudConsts.h"

ExpMeter::ExpMeter(const GameState& gameState, UiAssetsManager& assetsManager)
	: gameState(gameState)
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

bool ExpMeter::Update(const Input& input)
{
	bool result = Panel::Update(input);
	if (progressBar)
	{
		int exp = gameState.GetExp();
		progressBar->SetValue(exp / (float)GameConstants::MaxExp);
	}

	return result;
}