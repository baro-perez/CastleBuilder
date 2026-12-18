#include "ShopItemWidget.h"
#include <memory>
#include <Ui/Image.h>
#include <Hud/HudConsts.h>

ShopItemWidget::ShopItemWidget(
	const std::function<void(BuildingDefPtr)>& onBuy,
	UiAssetsManager& assetsManager) :
	assetsManager(assetsManager)
{
	Build(onBuy);
}

void ShopItemWidget::Build(const std::function<void(BuildingDefPtr)>& onBuy)
{
	const int sep = 4;
	borderThickness = 1.0f;
	color = Utils::Hex2SdlColor("#edeaca");
	float posY = 2;

	visible = false;

	nameLabel = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize),
		"NAME");
	nameLabel->hAlign = HAlign::Center;
	nameLabel->vAlign = VAlign::Top;
	nameLabel->shadow = false;
	nameLabel->color = UiColors::WindowText;
	nameLabel->offsetBegin.y = posY;
	posY += nameLabel->size.y + sep;

	descLabel = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::TinySize),
		"description");
	descLabel->hAlign = HAlign::Center;
	descLabel->vAlign = VAlign::Top;
	descLabel->shadow = false;
	descLabel->color = UiColors::WindowText;
	descLabel->offsetBegin.y = posY - 2;
	posY += descLabel->size.y + sep - 2;

	image = Add<Button>();
	image->hAlign = HAlign::Center;
	image->vAlign = VAlign::Top;
	image->offsetBegin.y = posY;
	image->size = { 92, 92 };
	image->onClick = [&, onBuy] { onBuy(buildingDef); };

	posY += image->size.y + sep;

	auto* coinPanel = Add<Panel>();
	coinPanel->hAlign = HAlign::Center;
	coinPanel->vAlign = VAlign::Top;
	coinPanel->offsetBegin.y = posY - 2;
	coinPanel->expandWidth = true;
	coinPanel->size.y = FontAssets::SmallSize + 4;
	//coinPanel->color = { 255, 255, 0, 255 };
	posY += image->size.y + sep;

	priceLabel = coinPanel->Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize),
		"888");
	priceLabel->hAlign = HAlign::Center;
	priceLabel->vAlign = VAlign::Top;
	priceLabel->shadow = false;
	priceLabel->color = UiColors::WindowText;
	priceLabel->offsetBegin.x = 16;
	priceLabel->offsetBegin.y = 2;
	priceLabel->offsetEnd.y = 2;

	auto* coinImg = coinPanel->Add<Image>();
	coinImg->texture = assetsManager.LoadTexture(ImgAssets::Coin);
	coinImg->hAlign = HAlign::Center;
	coinImg->vAlign = VAlign::Top;
	coinImg->size = { FontAssets::SmallSize, FontAssets::SmallSize };
	coinImg->offsetBegin.x = -(coinImg->size.x + 4);
	coinImg->offsetBegin.y = 2;
}

void ShopItemWidget::Set(BuildingDefPtr data)
{
	buildingDef = data;
	visible = data != nullptr;

	if (!data)
	{
		return;
	}

	if (image)
	{
		image->texture = assetsManager.LoadTexture(data->image);
	}

	if (nameLabel)
	{
		nameLabel->SetText(data->name);
	}

	if (descLabel)
	{
		descLabel->SetText(data->description);
	}

	if (priceLabel)
	{
		priceLabel->SetText(std::to_string(data->cost));
	}

	if (minLevelLabel)
	{
		minLevelLabel->SetText(
			"Level " + std::to_string(data->minLevel));
	}
}