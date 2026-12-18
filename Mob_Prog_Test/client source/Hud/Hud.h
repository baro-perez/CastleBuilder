#pragma once
#include <SDL.h>
#include <functional>
#include <string>
#include <GameInfrastructure/Renderer.h>
#include <UI/Widget.h>
#include <UI/UiAssetsManager.h>
#include <Core/UserProfile.h>

class Hud
{
public:
	std::function<void()> onZoomIn;
	std::function<void()> onZoomOut;
	std::function<void()> onToggleGrid;
	std::function<void()> onShop;

	Hud(Renderer& renderer, const std::string& assetsDir,
		const UserProfile& userProfile);

	// Returns true when the UI blocks the mouse input
	bool Update(float dTime, const Input& input, SDL_Point windowSize);
	void Draw(Renderer& renderer);

	inline UiAssetsManager& GetAssetsManager() { return assetsManager; }
	inline Widget* GetRoot() { return &root; }

private:

	void Build();

	void BuildRightPanel();
	void BuildBottomPanel();
	void BuildTopHud();
	void BuildCornerHud();

	const UserProfile& userProfile;

	UiAssetsManager assetsManager;

	// declared last: destroyed first, before the textures/fonts it uses
	Widget root;
};