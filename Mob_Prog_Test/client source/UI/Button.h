#pragma once
#include "Widget.h"
#include <functional>

class Button : public Widget
{
public:
	float pressedGrowFactor = -2.0;
	float hoverGrowFactor = 2.0;

	std::function<void()> onClick;

	// not owned
	SDL_Texture* texture = nullptr;

	SDL_Color modulateColor = { 0xFF, 0xFF, 0xFF, 0xFF };

	Button() { blocksInput = true; }

	bool Update(float dTime, const Input& input, bool inputBlocked) override;
	void Draw(Renderer& renderer) override;

private:
	bool hovered = false;
	bool pressed = false;
};