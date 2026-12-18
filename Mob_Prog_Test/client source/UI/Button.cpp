#include "Button.h"

bool Button::Update(float dTime, const Input& input, bool inputBlocked)
{
	if (!visible)
	{
		return false;
	}

	// Update children first
	for (auto& child : children)
	{
		inputBlocked |= child->Update(dTime, input, inputBlocked);
	}

	if (inputBlocked)
	{
		hovered = false;
		pressed = false;
		return true;
	}

	hovered = Contains(input.MousePos());
	pressed = hovered && input.ButtonDown(SDL_BUTTON_LEFT);

	bool clicked = false;
	if (hovered && input.Clicked(SDL_BUTTON_LEFT) && onClick)
	{
		clicked = true;
		onClick();
	}

	return hovered && (clicked || blocksInput);
}

void Button::Draw(Renderer& renderer)
{
	if (!visible)
	{
		return;
	}

	const float grow =
		pressed ? pressedGrowFactor :
		hovered ? hoverGrowFactor :
		0.0f;
	const SDL_FRect r{ rect.x - grow, rect.y - grow, rect.w + 2 * grow, rect.h + 2 * grow };
	if (texture)
	{
		renderer.DrawTexture(texture, r, modulateColor);
	}
	else
	{
		renderer.FillRect(r, modulateColor);
	}

	Widget::Draw(renderer);
}