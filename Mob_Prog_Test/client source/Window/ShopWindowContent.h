#pragma once
#include "ShopItemWidget.h"
#include <functional>
#include <vector>
#include <UI/Panel.h>
#include <UI/UiAssetsManager.h>
#include <Core/GameState.h>
#include <Config/Catalog.h>

class ShopWindowContent : public Panel
{
public:
	ShopWindowContent(
		const Catalog& catalog,
		const GameState& gameState,
		UiAssetsManager& assetsManager);

	bool Update(float dTime, const Input& input, bool inputBlocked) override;

	std::function<void(BuildingDefPtr)> onBuy;

private:
	const Catalog& catalog;
	const GameState& gameState;
	UiAssetsManager& assetsManager;

	void Build();
	void BuildSlots();

	const BuildingDef* SetBuildingSlot(
		const std::vector<BuildingDefPtr>& items,
		int index);

	void SetBuildingSlot(
		ShopItemWidget* slot,
		BuildingDefPtr config,
		int i,
		int slotsPerRow,
		float slotWidth,
		float slotHeight,
		float sepX,
		float sepY);

	const BuildingDefPtr ShopWindowContent::GetBuildingDef(
		const std::vector<BuildingDefPtr>& items,
		int itemIndex);

	Panel* panel = nullptr;
	float lastPanelWidth = 0;
	float lastPanelHeight = 0;
	int scrollPage = 0;

	std::vector<BuildingDefPtr> items;
	std::vector<ShopItemWidget*> slotWidgets = {};

	inline void ScrollPrev() { Scroll(false);  }
	inline void ScrollNext() { Scroll(true); }
	void Scroll(bool forward);

	void ShowWorkshops();
	void ShowDecorations();
};