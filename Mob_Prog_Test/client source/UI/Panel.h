#pragma once
#include "Widget.h"

class Panel : public Widget
{
public:
	SDL_Color color { 255, 255, 255, 0 };
	float borderThickness = 0.0f;
	SDL_Color borderColor { 0, 0, 0, 255 };
	void Draw(Renderer& renderer) override;
};