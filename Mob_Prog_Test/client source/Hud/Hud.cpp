#include "Hud.h"

#include <cmath>
#include <Utils.h>
#include <UI/Widget.h>
#include <UI/Panel.h>
#include <UI/Image.h>
#include <UI/Label.h>
#include <UI/Button.h>
#include <UI/ProgressBar.h>

#include "HudConsts.h"
#include "FriendsPanel.h"
#include "HapinessMeter.h"
#include "UserProfileWidget.h"
#include "ExpMeter.h"
#include "CoinsWidget.h"

Hud::Hud(Renderer& renderer, const std::string& assetsDir,
	const UserProfile& userProfile) :
	renderer(renderer),
	assetsManager(renderer, assetsDir),
	userProfile(userProfile)
{
	// Preload fonts
	assetsManager.LoadFont(FontAssets::Roboto, FontAssets::SmallSize);
	assetsManager.LoadFont(FontAssets::Roboto, FontAssets::MediumSize);
	assetsManager.LoadFont(FontAssets::Roboto, FontAssets::LargeSize);

	Build();
}

void Hud::Build()
{
	BuildRightPanel();
	BuildBottomPanel();
	BuildTopHud();
	BuildCornerHud();
}

bool Hud::Update(float dTime, const Input& input, SDL_Point windowSize)
{
	root.size = { (float)windowSize.x, (float)windowSize.y };
	root.Layout(SDL_FRect{ 0, 0, (float)windowSize.x, (float)windowSize.y });
	return root.Update(dTime, input, false);
}

void Hud::Draw(Renderer& renderer)
{
	root.Draw(renderer);
}

void Hud::BuildRightPanel()
{
	auto* panel = root.Add<Panel>();
	panel->hAlign = HAlign::Right;
	panel->vAlign = VAlign::Center;
	panel->size = { 32, 0 };
	panel->expandHeight = true;
	panel->offsetBegin = panel->offsetEnd = { 12, 12 };
	panel->color.a = 0x00;

	// Zoom In
	auto* zoomIn = panel->Add<Button>();
	zoomIn->texture = assetsManager.LoadTexture(ImgAssets::ZoomIn);
	zoomIn->hAlign = HAlign::Center;
	zoomIn->vAlign = VAlign::Top;
	zoomIn->size = { 32, 32 };
	zoomIn->offsetBegin = zoomIn->offsetEnd = { 0, 40 };
	zoomIn->onClick = [&] { if (onZoomIn) { onZoomIn(); } };

	// Zoom Out
	auto* zoomOut = panel->Add<Button>();
	zoomOut->texture = assetsManager.LoadTexture(ImgAssets::ZoomOut);
	zoomOut->hAlign = HAlign::Center;
	zoomOut->vAlign = VAlign::Top;
	zoomOut->size = { 32, 32 };
	zoomOut->offsetBegin = zoomOut->offsetEnd = { 0, 40 + 32 + 8 };
	zoomOut->onClick = [&] { if (onZoomOut) { onZoomOut(); } };

	// Toggle grid
	auto* toggleGrid = panel->Add<Button>();
	toggleGrid->texture = assetsManager.LoadTexture(ImgAssets::Grid);
	toggleGrid->hAlign = HAlign::Center;
	toggleGrid->vAlign = VAlign::Top;
	toggleGrid->size = { 32, 32 };
	toggleGrid->offsetBegin = toggleGrid->offsetEnd = { 0, 40 + (32 + 8) * 2 };
	toggleGrid->onClick = [&] { if (onToggleGrid) { onToggleGrid(); } };
}

void Hud::BuildBottomPanel()
{
	auto* panel = root.Add<Panel>();
	panel->hAlign = HAlign::Center;
	panel->vAlign = VAlign::Bottom;
	panel->size = { 0, 150 };
	panel->expandWidth = true;
	panel->color = HudColors::BottomPanelColor;

	// Friends panel
	auto* friendsPanel = panel->Add<FriendsPanel>(userProfile, assetsManager);
	friendsPanel->hAlign = HAlign::Right;
	friendsPanel->vAlign = VAlign::Center;
	friendsPanel->color.a = 0;
	friendsPanel->borderColor = SDL_Color{ 0xFF, 0x70, 0, 0xFF };
	friendsPanel->borderThickness = 2;
	friendsPanel->expandWidth = true;
	friendsPanel->expandHeight = true;
	friendsPanel->offsetBegin = { 16, 16 };
	friendsPanel->offsetEnd = { 16 + 128 + 8, 16 };

	// Shop Button
	auto* shopButton = panel->Add<Button>();
	shopButton->texture = assetsManager.LoadTexture(ImgAssets::Shop);
	shopButton->hAlign = HAlign::Right;
	shopButton->vAlign = VAlign::Center;
	shopButton->size = { 128, 128 };
	shopButton->offsetBegin = shopButton->offsetEnd = { 16, 0 };
	shopButton->onClick = [&] { if (onShop) { onShop(); } };
}

void Hud::BuildTopHud()
{
	auto* happynessMeter = root.Add<HapinessMeter>(userProfile, assetsManager);
	happynessMeter->hAlign = HAlign::Center;
	happynessMeter->vAlign = VAlign::Top;
	happynessMeter->size = { 400, 60 };
	happynessMeter->offsetBegin = { 0, 16 };
	//happynessMeter->color = Utils::Hex2SdlColor("#FFFF00");
}

void Hud::BuildCornerHud()
{
	const int sep = 4;

	auto* panel = root.Add<Panel>();
	panel->offsetBegin = { 16, 16 };

	auto* userProfileWidget = panel->Add<UserProfileWidget>(
		userProfile, assetsManager);
	userProfileWidget->hAlign = HAlign::Left;
	userProfileWidget->vAlign = VAlign::Top;
	//userProfileWidget->color = Utils::Hex2SdlColor("#70FF00");

	auto* expMeter = panel->Add<ExpMeter>(userProfile, assetsManager);
	expMeter->hAlign = HAlign::Left;
	expMeter->vAlign = VAlign::Top;
	expMeter->size = { 200, FontAssets::MediumSize };
	expMeter->offsetBegin = { 0, userProfileWidget->size.y + sep };
	//expMeter->color = Utils::Hex2SdlColor("#707000");

	panel->size = {
		std::max(userProfileWidget->size.x, expMeter->size.x),
		userProfileWidget->size.y + sep + expMeter->size.y
	};
	//panel->color = Utils::Hex2SdlColor("#FF7070");
}