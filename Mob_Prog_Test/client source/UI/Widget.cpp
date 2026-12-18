#include "Widget.h"
#include <algorithm>

bool Widget::Remove(Widget* widget)
{
	for (auto it = children.begin(); it != children.end(); ++it)
	{
		if (it->get() == widget)
		{
			children.erase(it);
			return true;
		}
	}
	return false;
}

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
		x = parent.x + (parent.w - w + offsetBegin.x - offsetEnd.x) * 0.5f;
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
	if (vAlign == VAlign::Center)
	{
		y = parent.y + (parent.h - h + offsetBegin.y - offsetEnd.y) * 0.5f;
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

bool Widget::Update(float dTime, const Input& input, bool inputBlocked)
{
	if (!visible)
	{
		return false;
	}

	//Update backwards (if drawn last, might block input first)
	for (int i = (int)children.size() - 1; i >= 0; --i)
	{
		inputBlocked |= children[i]->Update(dTime, input, inputBlocked);
	}
	return inputBlocked || (blocksInput && Contains(input.MousePos()));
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