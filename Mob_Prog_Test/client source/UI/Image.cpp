#include "Image.h"

void Image::Draw(Renderer& renderer)
{
	if (!visible)
	{
		return;
	}

	if (texture)
	{
		renderer.DrawTexture(texture, rect, modulateColor);
	}
	else
	{
		// Fallback
		renderer.FillRect(rect, SDL_Color {0xFF, 0x0, 0xFF, 0xFF});
	}

	Widget::Draw(renderer);
}