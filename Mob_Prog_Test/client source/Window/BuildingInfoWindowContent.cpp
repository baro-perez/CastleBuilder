#include "BuildingInfoWindowContent.h"
#include <Hud/HudConsts.h>
#include <UI/Label.h>
#include <UI/Image.h>
#include <UI/Button.h>

BuildingInfoWindowContent::BuildingInfoWindowContent(
		const Building& building,
		GameState& gameState,
		Renderer& renderer,
		UiAssetsManager& assetsManager) :
	building(building),
	gameState(gameState)
{
	Build(renderer, assetsManager);
}

void BuildingInfoWindowContent::Build(
	Renderer& renderer,
	UiAssetsManager& assetsManager)
{
	expandWidth = true;
	expandHeight = true;
	color = { 255, 128, 128, 0 };

	const auto& config = building.GetConfig();
	const float sep = 4;
	float posY = 0;

	auto* posLabel = Add<Label>(
		renderer,
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize),
		Utils::Format("Located at (%d, %d)", building.GetPositionX(), building.GetPositionY())
	);
	posLabel->shadow = false;
	posLabel->color = HudColors::WindowText;
	posLabel->hAlign = HAlign::Center;
	posLabel->vAlign = VAlign::Top;
	posLabel->offsetBegin.y = posY;

	posY += posLabel->size.y + sep;

	auto* desc = Add<Label>(
		renderer,
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize),
		config.description
	);
	desc->shadow = false;
	desc->color = HudColors::WindowText;
	desc->hAlign = HAlign::Center;
	desc->vAlign = VAlign::Top;
	desc->offsetBegin.y = posY;

	posY += desc->size.y + sep;

	auto* img = Add<Image>();
	img->texture = assetsManager.LoadTexture(config.image);
	int imgW = 0, imgH = 0;
	if (SDL_QueryTexture(img->texture, nullptr, nullptr, &imgW, &imgH) != 0)
	{
		throw std::runtime_error(SDL_GetError());
	}
	img->hAlign = HAlign::Center;
	img->vAlign = VAlign::Top;
	img->offsetBegin.y = posY;
	img->size = { (float)imgW, (float)imgH };

	posY += img->size.y + sep;

	auto* button = Add<Button>();
	auto* buttonLabel = button->Add<Label>(
		renderer,
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::MediumSize),
		Utils::Format("Delete", building.GetPositionX(), building.GetPositionY())
	);
	buttonLabel->offsetBegin = { 8, 8 };
	buttonLabel->offsetEnd = { 8, 8 };
	buttonLabel->shadow = false;
	buttonLabel->hAlign = HAlign::Center;
	buttonLabel->vAlign = VAlign::Center;

	button->modulateColor = Utils::Hex2SdlColor("#e50050");
	button->hAlign = HAlign::Center;
	button->vAlign = VAlign::Top;
	button->offsetBegin.y = posY;
	button->size = 
	{
		buttonLabel->size.x + buttonLabel->offsetBegin.x + buttonLabel->offsetEnd.x,
		buttonLabel->size.y + buttonLabel->offsetBegin.y + buttonLabel->offsetEnd.y,
	};
	button->onClick = [&]
		{
			gameState.DeleteBuilding(building.GetPositionX(), building.GetPositionY());
			if (onClose) { onClose(); }
		};

	posY += button->size.y + sep;

	size.y = posY - sep;
}