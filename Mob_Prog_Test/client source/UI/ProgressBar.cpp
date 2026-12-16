#include "ProgressBar.h"
#include <algorithm>

void ProgressBar::Draw(Renderer& renderer)
{
	if (!visible)
	{
		return;
	}

	renderer.FillRect(rect, borderColor);
	const SDL_FRect inner{ rect.x + 1, rect.y + 1, rect.w - 2, rect.h - 2 };
	renderer.FillRect(inner, backColor);
	const SDL_FRect fill{ inner.x, inner.y, inner.w * std::clamp(value, 0.0f, 1.0f), inner.h };
	renderer.FillRect(fill, fillColor);
	Widget::Draw(renderer);
}