#include "Widget.h"
#include <algorithm>

void Widget::Layout(const SDL_FRect& parent)
{
	const float w = expandWidth ? 
		parent.w - offsetBegin.x - offsetEnd.x : 
		size.x;
	const float h = expandHeight ? 
		parent.h - offsetBegin.y - offsetEnd.y :
		size.y;

	float x;
	if (hAlign == HAlign::Center)
	{
		x = parent.x + (parent.w - w + offsetEnd.x - offsetBegin.x) * 0.5f;
	}
	else if (hAlign == HAlign::Right)
	{
		x = parent.x + parent.w - w - offsetEnd.x;
	}
	else
	{
		// Assuming HAlign::Left
		x = parent.x + offsetBegin.x;
	}

	float y;
	if (vAlign == VAlign::Middle)
	{
		y = parent.y + (parent.h - h) * 0.5f + offsetBegin.y;
		y = parent.y + (parent.h - h + offsetEnd.y - offsetBegin.y) * 0.5f;
	}
	else if (vAlign == VAlign::Bottom)
	{
		y = parent.y + parent.h - h - offsetEnd.y;
	}
	else
	{
		// Assuming VAlign::Top
		y = parent.y + offsetBegin.y;
	}

	rect = { x, y, w, h };
	for (auto& child : children)
	{
		child->Layout(rect);
	}
}

bool Widget::Update(const Input& input)
{
	if (!visible)
	{
		return false;
	}

	bool over = false;
	for (auto& child : children)
	{
		over |= child->Update(input);
	}
	return over || (blocksInput && Contains(input.MousePos()));
}

void Widget::Draw(Renderer& renderer)
{
	if (!visible)
	{
		return;
	}

	for (auto& child : children)
	{
		child->Draw(renderer);
	}
}

bool Widget::Contains(SDL_FPoint p) const
{
	return 
		p.x >= rect.x &&
		p.y >= rect.y &&
		p.x < rect.x + rect.w &&
		p.y < rect.y + rect.h;
}