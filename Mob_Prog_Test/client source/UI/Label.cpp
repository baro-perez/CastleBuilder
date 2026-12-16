#include "Label.h"

Label::Label(Renderer& renderer, TTF_Font* font, const std::string& text)
	: renderer(renderer), font(font)
{
	SetText(text);
}

void Label::SetText(const std::string& newText)
{
	if (newText == text && texture)
	{
		return;
	}

	text = newText;
	int w = 0, h = 0;
	texture = renderer.CreateText(font, text, w, h);
	
	// so alignment works with the real text size
	size = { (float)w, (float)h };
}

void Label::Draw(Renderer& r)
{
	if (!visible)
	{
		return;
	}

	if (texture)
	{
		if (shadow)
		{
			SDL_SetTextureColorMod(texture.get(), 0, 0, 0);
			r.DrawTexture(texture.get(), SDL_FRect{ rect.x + 1, rect.y + 1, rect.w, rect.h });
		}
		SDL_SetTextureColorMod(texture.get(), color.r, color.g, color.b);
		r.DrawTexture(texture.get(), rect);
	}
	Widget::Draw(r);
}