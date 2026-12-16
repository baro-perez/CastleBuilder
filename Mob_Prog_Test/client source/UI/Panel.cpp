#include "Panel.h"

void Panel::Draw(Renderer& renderer)
{
	if (!visible)
	{
		return;
	}

	if (borderThickness > 0 && borderColor.a > 0)
	{
		// left border
		renderer.FillRect({
			rect.x - borderThickness,
			rect.y - borderThickness,
			borderThickness,
			rect.h + borderThickness * 2,
			},
			borderColor);

		// top border
		renderer.FillRect({
			rect.x,
			rect.y - borderThickness,
			rect.w,
			borderThickness,
			},
			borderColor);

		// right border
		renderer.FillRect({
			rect.x + rect.w,
			rect.y - borderThickness,
			borderThickness,
			rect.h + borderThickness * 2,
			},
			borderColor);

		// bottom border
		renderer.FillRect({
			rect.x,
			rect.y + rect.h,
			rect.w,
			borderThickness,
			},
			borderColor);
	}
	
	if (color.a > 0)
	{
		renderer.FillRect(rect, color);
	}

	Widget::Draw(renderer);
}