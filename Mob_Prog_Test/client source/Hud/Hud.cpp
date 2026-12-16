#include "Hud.h"
#include <algorithm>
#include <cstdio>
#include <stdexcept>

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
	const UserProfile& userProfile, const GameState& gameState) :
	renderer(renderer),
	assetsDir(assetsDir),
	userProfile(userProfile),
	gameState(gameState)
{
	// Preload fonts
	LoadFont(FontAssets::Roboto, FontAssets::SmallSize);
	LoadFont(FontAssets::Roboto, FontAssets::MediumSize);
	LoadFont(FontAssets::Roboto, FontAssets::LargeSize);

	Build();
}

SDL_Texture* Hud::LoadTexture(const std::string& file)
{
	auto it = textures.find(file);
	if (it != textures.end())
	{
		return it->second.get();
	}

	TexturePtr texture = renderer.LoadTexture(assetsDir + "img/" + file);
	if (!texture) std::printf("UI image '%s' not found.\n", file.c_str());
	SDL_Texture* raw = texture.get();
	textures[file] = std::move(texture);
	return raw;
}

std::map<int, FontPtr>& Hud::GetFontPack(const std::string& ttfFile)
{
	auto it = fonts.find(ttfFile);
	if (it == fonts.end())
	{
		it = fonts.emplace(ttfFile, std::map<int, FontPtr>{}).first;
	}
	return it->second;
}

TTF_Font* Hud::LoadFont(const std::string& ttfFile, int size)
{
	auto& fontPack = GetFontPack(ttfFile);
	auto it = fontPack.find(size);
	if (it != fontPack.end())
	{
		return it->second.get();
	}
	FontPtr font;
	font.reset(TTF_OpenFont((assetsDir + "img/fonts/" + ttfFile).c_str(), size));
	if (!font.get())
	{
		std::printf("Font '%s' not found.\n", ttfFile.c_str());
	}

	TTF_Font* raw = font.get();
	fontPack[size] = std::move(font);
	return raw;
}

void Hud::Build()
{
	BuildRightPanel();
	BuildBottomPanel();
	BuildTopHud();
	BuildCornerHud();
}

bool Hud::Update(const Input& input, SDL_Point windowSize)
{
	root.size = { (float)windowSize.x, (float)windowSize.y };
	root.Layout(SDL_FRect{ 0, 0, (float)windowSize.x, (float)windowSize.y });
	return root.Update(input);
}

void Hud::Draw(Renderer& renderer)
{
	root.Draw(renderer);
}

void Hud::BuildRightPanel()
{
	auto* panel = root.Add<Panel>();
	panel->hAlign = HAlign::Right;
	panel->vAlign = VAlign::Middle;
	panel->size = { 32, 0 };
	panel->expandHeight = true;
	panel->offsetBegin = panel->offsetEnd = { 12, 12 };
	panel->color.a = 0x00;

	// Zoom In
	auto* zoomIn = panel->Add<Button>();
	zoomIn->texture = LoadTexture(ImgAssets::ZoomIn);
	zoomIn->hAlign = HAlign::Center;
	zoomIn->vAlign = VAlign::Top;
	zoomIn->size = { 32, 32 };
	zoomIn->offsetBegin = zoomIn->offsetEnd = { 0, 40 };
	zoomIn->onClick = [&] { if (onZoomIn) { onZoomIn(); } };

	// Zoom Out
	auto* zoomOut = panel->Add<Button>();
	zoomOut->texture = LoadTexture(ImgAssets::ZoomOut);
	zoomOut->hAlign = HAlign::Center;
	zoomOut->vAlign = VAlign::Top;
	zoomOut->size = { 32, 32 };
	zoomOut->offsetBegin = zoomOut->offsetEnd = { 0, 40 + 32 + 8 };
	zoomOut->onClick = [&] { if (onZoomOut) { onZoomOut(); } };
}

void Hud::BuildBottomPanel()
{
	auto* panel = root.Add<Panel>();
	panel->hAlign = HAlign::Center;
	panel->vAlign = VAlign::Bottom;
	panel->size = { 0, 150 };
	panel->expandWidth = true;
	panel->color = Utils::Hex2SdlColor("#ffa800");

	// Friends panel
	auto* friendsPanel = panel->Add<FriendsPanel>(userProfile);
	friendsPanel->hAlign = HAlign::Right;
	friendsPanel->vAlign = VAlign::Middle;
	friendsPanel->color.a = 0;
	friendsPanel->borderColor = SDL_Color{ 0xFF, 0x70, 0, 0xFF };
	friendsPanel->borderThickness = 2;
	friendsPanel->expandWidth = true;
	friendsPanel->expandHeight = true;
	friendsPanel->offsetBegin = { 16, 16 };
	friendsPanel->offsetEnd = { 16 + 128 + 8, 16 };

	// Shop Button
	auto* shopButton = panel->Add<Button>();
	shopButton->texture = LoadTexture(ImgAssets::Shop);
	shopButton->hAlign = HAlign::Right;
	shopButton->vAlign = VAlign::Middle;
	shopButton->size = { 128, 128 };
	shopButton->offsetBegin = shopButton->offsetEnd = { 16, 0 };
	shopButton->onClick = [&] { if (onShop) { onShop(); } };
}

void Hud::BuildTopHud()
{
	auto* happynessMeter = root.Add<HapinessMeter>(gameState);
	happynessMeter->hAlign = HAlign::Center;
	happynessMeter->vAlign = VAlign::Top;
	happynessMeter->size = { 400, 60 };
	happynessMeter->offsetBegin = { 0, 16 };
	happynessMeter->color = Utils::Hex2SdlColor("#FFFF00");
}

void Hud::BuildCornerHud()
{
	const int offsetX = 16;
	const int offsetY = 16;
	const int setaration = 4;

	const int profileHeight = 32;
	auto* userProfileWidget = root.Add<UserProfileWidget>(userProfile);
	userProfileWidget->hAlign = HAlign::Left;
	userProfileWidget->vAlign = VAlign::Top;
	userProfileWidget->size = { 200, profileHeight };
	userProfileWidget->offsetBegin = { offsetX, offsetY };
	userProfileWidget->color = Utils::Hex2SdlColor("#70FF00");

	const int expHeight = 50;
	auto* expMeter = root.Add<ExpMeter>(gameState);
	expMeter->hAlign = HAlign::Left;
	expMeter->vAlign = VAlign::Top;
	expMeter->size = { 200, expHeight };
	expMeter->offsetBegin = { offsetX, offsetY + profileHeight };
	expMeter->color = Utils::Hex2SdlColor("#707000");

	const int coinsHeight = 50;
	auto* coinsWidget = root.Add<CoinsWidget>(gameState);
	coinsWidget->hAlign = HAlign::Left;
	coinsWidget->vAlign = VAlign::Top;
	coinsWidget->size = { 200, coinsHeight };
	coinsWidget->offsetBegin = { offsetX, offsetY + profileHeight + expHeight };
	coinsWidget->color = Utils::Hex2SdlColor("#FF7000");
}