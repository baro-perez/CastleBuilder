#pragma once
#include "Widget.h"

class Image : public Widget
{
public:
	// not owned
	SDL_Texture* texture = nullptr; 
	SDL_Color modulateColor = { 0xFF, 0xFF, 0xFF, 0xFF };
	void Draw(Renderer& renderer) override;
};