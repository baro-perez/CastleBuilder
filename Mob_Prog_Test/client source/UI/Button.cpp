#include "Button.h"

bool Button::Update(float dTime, const Input& input, bool inputBlocked)
{
	if (!visible)
	{
		return false;
	}

	// Update backwards (if drawn last, might block input first)
	// Don't use Widget::Update because we don't want to self-block
	for (int i = (int)children.size() - 1; i >= 0; --i)
	{
		inputBlocked |= children[i]->Update(dTime, input, inputBlocked);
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