#pragma once
#include "ShopWindowContent.h"
#include <UI/Button.h>
#include <Hud/HudConsts.h>
#include <algorithm>
#include <UI/Label.h>

ShopWindowContent::ShopWindowContent(
		const Catalog& catalog,
		const GameState& gameState,
		UiAssetsManager& assetsManager) :
	catalog(catalog),
	gameState(gameState),
	assetsManager(assetsManager)
{
	Build();
}

void ShopWindowContent::Build()
{
	expandWidth = true;
	expandHeight = true;

	// Next
	auto* decButton = Add<Button>();
	decButton->texture = assetsManager.LoadTexture("decoration/bridge.png");
	decButton->hAlign = HAlign::Left;
	decButton->vAlign = VAlign::Top;
	decButton->size = { 32, 32 };
	decButton->onClick = std::bind(&ShopWindowContent::ShowDecorations, this);

	auto* workButton = Add<Button>();
	workButton->texture = assetsManager.LoadTexture("workshop/property.png");
	workButton->hAlign = HAlign::Left;
	workButton->vAlign = VAlign::Top;
	workButton->size = { 32, 32 };
	workButton->offsetBegin.y = 32 + 4;
	workButton->onClick = std::bind(&ShopWindowContent::ShowWorkshops, this);

	// Next
	auto* prev = Add<Button>();
	prev->texture = assetsManager.LoadTexture(ImgAssets::ArrowLeft);
	prev->hAlign = HAlign::Left;
	prev->vAlign = VAlign::Center;
	prev->size = { 32, 32 };
	prev->onClick = std::bind(&ShopWindowContent::ScrollPrev, this);

	// Previous
	auto* next = Add<Button>();
	next->texture = assetsManager.LoadTexture(ImgAssets::ArrowRight);
	next->hAlign = HAlign::Right;
	next->vAlign = VAlign::Center;
	next->size = { 32, 32 };
	next->onClick = std::bind(&ShopWindowContent::ScrollNext, this);

	const int sep = 8;
	panel = Add<Panel>();
	panel->color = { 255, 255, 255, 0 };
	panel->hAlign = HAlign::Left;
	panel->offsetBegin.x = next->size.x + sep;
	panel->offsetEnd.x = prev->size.x + sep;
	panel->expandWidth = true;
	panel->expandHeight = true;

	ShowWorkshops();
}

bool ShopWindowContent::Update(float dTime, const Input& input, bool inputBlocked)
{
	bool result = Panel::Update(dTime, input, inputBlocked);

	if (lastPanelWidth != panel->rect.w ||
		lastPanelHeight != panel->rect.h)
	{
		BuildSlots();
	}
	return result;
}

void ShopWindowContent::BuildSlots()
{
	const float slotWidth = 130;
	const float slotHeight = 150;
	const float minSep = 8;

	// slots in x axis
	float panelWidth = panel->rect.w;
	int slotsX = (int)std::floor(panelWidth / slotWidth);
	float slotsWidth = slotsX * slotWidth;

	// Account for the minimum separation, if not enough, reduce number of slots
	auto extraRoomX = panelWidth - (slotsWidth + (slotsX - 1) * minSep);
	while (extraRoomX < 0)
	{
		slotsX--;
		slotsWidth -= slotWidth;
		extraRoomX = panelWidth - (slotsWidth + (slotsX - 1) * minSep);
	}

	// slots in y axis
	float panelHeight = panel->rect.h;
	int slotsY = (int)std::floor(panelHeight / slotHeight);
	float slotsHeight = slotsY * slotHeight;

	// Account for the minimum separation, if not enough, reduce number of slots
	auto extraRoomY = panelHeight - (slotsHeight + (slotsY - 1) * minSep);
	while (extraRoomY < 0)
	{
		slotsY--;
		slotsHeight -= slotHeight;
		extraRoomY = panelHeight - (slotsHeight + (slotsY - 1) * minSep);
	}

	int slotsPerPage = slotsX * slotsY;
	scrollPage = slotsPerPage <= 0 || items.size() <= 0 ? 0 :
		std::clamp(scrollPage, 0, (int)std::ceil(items.size() / (float)slotsPerPage) - 1);

	// We're going to spread evenly
	float sepX = (panelWidth - slotsWidth) / (slotsX + 1);
	float sepY = (panelHeight - slotsHeight) / (slotsY + 1);

	// Remove excess slots
	int i;
	for (i = slotsPerPage; i < slotWidgets.size(); ++i)
	{
		SetBuildingSlot(slotWidgets[i], nullptr, i, slotsX, slotWidth, slotHeight, sepX, sepY);
	}

	if (slotWidgets.size() > slotsPerPage)
	{
		slotWidgets.erase(slotWidgets.begin() + slotsPerPage, slotWidgets.end());
	}

	// Set existing slots
	for (i = 0; i < slotsPerPage && i < slotWidgets.size(); ++i)
	{
		auto buildingDef = GetBuildingDef(items, i + scrollPage * slotsPerPage);
		SetBuildingSlot(slotWidgets[i], buildingDef, i, slotsX, slotWidth, slotHeight, sepX, sepY);
	}

	// Create new slots
	for (; i < slotsPerPage; ++i)
	{
		auto buildingDef = GetBuildingDef(items, i + scrollPage * slotsPerPage);
		auto slot = panel->Add<ShopItemWidget>(
			onBuy,
			assetsManager);
		slotWidgets.push_back(slot);
		SetBuildingSlot(slot, buildingDef, i, slotsX, slotWidth, slotHeight, sepX, sepY);
	}

	lastPanelWidth = panelWidth;
	lastPanelHeight = panelHeight;
}

const BuildingDefPtr ShopWindowContent::GetBuildingDef(
	const std::vector<BuildingDefPtr>& itemsV,
	int itemIndex)
{
	return itemIndex < itemsV.size() ?
		itemsV[itemIndex] : nullptr;
}

void ShopWindowContent::SetBuildingSlot(
	ShopItemWidget* slot,
	BuildingDefPtr config,
	int i,
	int slotsPerRow,
	float slotWidth,
	float slotHeight,
	float sepX,
	float sepY)
{
	int x = i % slotsPerRow;
	int y = i / slotsPerRow;

	slot->offsetBegin.x = sepX + (sepX + slotWidth) * x;
	slot->offsetBegin.y = sepY + (sepY + slotHeight) * y;
	slot->hAlign = HAlign::Left;
	slot->vAlign = VAlign::Top;
	slot->size = { slotWidth, slotHeight };
	slot->Set(config);
	//slot->color = i & 1 ?
	//	SDL_Color{ 255, 128, 0, 255 } :
	//	SDL_Color{ 255, 255, 0, 255 };
}

void ShopWindowContent::Scroll(bool fwd)
{
	scrollPage = slotWidgets.size() <= 0 || items.size() <= 0 ? 0 :
		std::clamp(scrollPage + (fwd ? 1 : -1),
		0, (int)std::ceil(items.size() / (float)slotWidgets.size()) - 1);

	for (int i = 0; i < slotWidgets.size(); ++i)
	{
		auto buildingDef = GetBuildingDef(items, i + scrollPage * (int)slotWidgets.size());
		slotWidgets[i]->Set(buildingDef);
	}
}

void ShopWindowContent::ShowWorkshops()
{
	items.clear();
	Utils::AddRange(items, catalog.GetWorkshops());
	BuildSlots();
}

void ShopWindowContent::ShowDecorations()
{

	items.clear();
	Utils::AddRange(items, catalog.GetDecorations());
	BuildSlots();
}
