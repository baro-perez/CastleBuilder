#pragma once
#include "Widget.h"

class ProgressBar : public Widget
{
public:
	SDL_Color fillColor{ 0, 255, 0, 255 };
	SDL_Color backColor{ 128, 128, 128, 255 };
	SDL_Color borderColor{ 60, 60, 60, 255 };

	void Draw(Renderer& renderer) override;

	inline float GetValue() const { return value; }
	float SetValue(float v);

private:
	float value = 0.0f;   // 0..1
};