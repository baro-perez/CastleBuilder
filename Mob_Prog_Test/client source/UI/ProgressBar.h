#pragma once
#include "Widget.h"

class ProgressBar : public Widget
{
public:
	float value = 0.0f;   // 0..1
	SDL_Color fillColor{ 240, 176, 40, 255 };
	SDL_Color backColor{ 150, 150, 150, 255 };
	SDL_Color borderColor{ 60, 60, 60, 255 };

	void Draw(Renderer& renderer) override;
};