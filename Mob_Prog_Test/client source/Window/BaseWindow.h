#pragma once
#include <functional>
#include <SDL.h>
#include <UI/Panel.h>
#include <GameInfrastructure/Renderer.h>
#include <UI/UiAssetsManager.h>

class BaseWindow : public Panel
{
public:
	BaseWindow(
		std::string name,
		SDL_FPoint size,
		Renderer& renderer,
		UiAssetsManager& assetsManager);

	std::function<void()> onClose;
	inline Widget* GetContainer() { return container; }

private:
	void Build(
		Renderer& renderer,
		std::string name,
		UiAssetsManager& assetsManager,
		SDL_FPoint size);

	Widget* container;
};