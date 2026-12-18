#pragma once
#include <SDL.h>
#include <functional>
#include <string>
#include <GameInfrastructure/Renderer.h>
#include <UI/Widget.h>
#include <UI/ModalWindow.h>
#include <UI/UiAssetsManager.h>
#include <Core/UserProfile.h>
#include <Window/BaseWindow.h>
#include <ActionList.h>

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

	template<typename T, typename ...Args>
	inline T* AddModal(
		std::string name,
		SDL_FPoint size, 
		ModalWindow<BaseWindow>*& createdWidget,
		Args && ...args);

	inline void RemoveModal(Widget* modal)
	{
		root.Remove(modal);
	}

	inline UiAssetsManager& GetAssetsManager() { return assetsManager; }

private:
	inline Widget* GetRoot() { return &root; }

	void Build();

	void BuildRightPanel();
	void BuildBottomPanel();
	void BuildTopHud();
	void BuildCornerHud();

	const UserProfile& userProfile;
	Renderer& renderer;

	UiAssetsManager assetsManager;

	// declared last: destroyed first, before the textures/fonts it uses
	Widget root;
};


template<typename T, typename ...Args>
inline T* Hud::AddModal(
	std::string name,
	SDL_FPoint size,
	ModalWindow<BaseWindow>*& createdWidget,
	Args && ...args)
{
	auto* modal = root.Add<ModalWindow<BaseWindow>>(
		name, size,
		renderer,
		assetsManager
	);
	createdWidget = modal;
	auto* window = modal->GetChild();
	return window->GetContainer()->Add<T>(std::forward<Args>(args)...);
}