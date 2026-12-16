#pragma once
#include <SDL.h>
#include <SDL_ttf.h>
#include "Widget.h"
#include <GameInfrastructure/Input.h>
#include <GameInfrastructure/Renderer.h>

class Label : public Widget
{
public:
	SDL_Color color{ 0xFF, 0xFF, 0xFF, 0xFF };
	SDL_Color modulateColor{ 0xFF, 0xFF, 0xFF, 0xFF };
	bool shadow = true;

	Label(Renderer& renderer, TTF_Font* font, const std::string& text = "");
	void SetText(const std::string& newText);
	void Draw(Renderer& renderer) override;

private:
	Renderer& renderer;
	TTF_Font* font;
	std::string text;
	TexturePtr texture;
};