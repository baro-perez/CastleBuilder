#pragma once
#include <functional>
#include <UI/Panel.h>
#include <UI/Label.h>
#include <UI/Button.h>
#include <UI/UiAssetsManager.h>
#include <Config/BuildingDef.h>

typedef std::shared_ptr<const BuildingDef> BuildingDefPtr;

class ShopItemWidget : public Panel
{
public:
	ShopItemWidget(
	const std::function<void(BuildingDefPtr)>& onBuy,
		UiAssetsManager& assetsManager);

	void Set(BuildingDefPtr data);

	inline static const float Size = 64;

private:
	UiAssetsManager& assetsManager;
	BuildingDefPtr buildingDef;

	Button* image = nullptr;
	Label* nameLabel = nullptr;
	Label* descLabel = nullptr;
	Label* priceLabel = nullptr;
	Label* minLevelLabel = nullptr;
	
	void Build(const std::function<void(BuildingDefPtr)>& onBuy);
};