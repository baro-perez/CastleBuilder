#pragma once
#include <SDL.h>
#include <functional>
#include <string>
#include <map>
#include <GameInfrastructure/Renderer.h>
#include <UI/Widget.h>
#include <Core/GameState.h>
#include <Core/UserProfile.h>

class Hud
{
public:
	std::function<void()> onZoomIn;
	std::function<void()> onZoomOut;
	std::function<void()> onShop;

	Hud(Renderer& renderer, const std::string& assetsDir,
		const UserProfile& userProfile, const GameState& gameState);

	// Returns true when the UI blocks the mouse input
	bool Update(const Input& input, SDL_Point windowSize);
	void Draw(Renderer& renderer);

private:
	SDL_Texture* LoadTexture(const std::string& file);
	TTF_Font* LoadFont(const std::string& ttfFile, int size);
	std::map<int, FontPtr>& GetFontPack(const std::string& ttfFile);

	void Build();

	void BuildRightPanel();
	void BuildBottomPanel();
	void BuildTopHud();
	void BuildCornerHud();

	const UserProfile& userProfile;
	const GameState& gameState;
	Renderer& renderer;
	std::string assetsDir;

	// Owned assets
	std::map<std::string, TexturePtr> textures;
	std::map<std::string, std::map<int, FontPtr>> fonts;

	// declared last: destroyed first, before the textures/fonts it uses
	Widget root;
};