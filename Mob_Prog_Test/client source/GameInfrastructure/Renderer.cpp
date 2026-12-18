#include "Renderer.h"
#include <SDL_image.h>
#include <stdexcept>
#include <Utils.h>

Renderer::Renderer(const char* title, int width, int height)
{
	//Create window
	window = SDL_CreateWindow(title,
		SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		width, height, SDL_WINDOW_RESIZABLE);
	if (!window)
	{
		throw std::runtime_error(SDL_GetError());
	}

	//Create renderer
	sdlRenderer = SDL_CreateRenderer(window, -1,
		SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	if (!sdlRenderer)
	{
		sdlRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
	}
	if (!sdlRenderer)
	{
		throw std::runtime_error(SDL_GetError());
	}

	if (SDL_SetRenderDrawBlendMode(sdlRenderer, SDL_BLENDMODE_BLEND) != 0)
	{
		throw std::runtime_error(SDL_GetError());
	}
}

Renderer::~Renderer()
{
	if (sdlRenderer)
	{
		SDL_DestroyRenderer(sdlRenderer);
	}
	if (window)
	{
		SDL_DestroyWindow(window);
	}
}

void Renderer::BeginFrame()
{
	SDL_SetRenderDrawColor(sdlRenderer, 0x20, 0x20, 0x30, 0xFF);
	SDL_RenderClear(sdlRenderer);
}

void Renderer::EndFrame()
{
	SDL_RenderPresent(sdlRenderer);
}

TexturePtr Renderer::LoadTexture(const std::string& path)
{
	return TexturePtr(IMG_LoadTexture(sdlRenderer, path.c_str()));
}

TexturePtr Renderer::CreatePlaceholderTexture(int w, int h)
{
	SDL_Texture* tex = SDL_CreateTexture(sdlRenderer,
		SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, w, h);
	if (!tex)
	{
		return nullptr;
	}

	SDL_SetRenderTarget(sdlRenderer, tex);

	// Create checkerboard
	constexpr int kCell = 8;
	for (int y = 0; y < h; y += kCell)
	{
		for (int x = 0; x < w; x += kCell)
		{
			bool odd = ((x / kCell) + (y / kCell)) % 2 == 0;
			SDL_SetRenderDrawColor(sdlRenderer, 
				192, odd ? 192 : 32, 192, 255);
			SDL_Rect r{ x, y, kCell, kCell };
			SDL_RenderFillRect(sdlRenderer, &r);
		}
	}

	SDL_SetRenderTarget(sdlRenderer, nullptr);
	return TexturePtr(tex);
}

void Renderer::DrawTexture(SDL_Texture* tex, const SDL_FRect& dst)
{
	SDL_RenderCopyF(sdlRenderer, tex, nullptr, &dst);
}

void Renderer::DrawTexture(SDL_Texture* tex,
	const SDL_FRect& dst, SDL_Color mod,
	float modStrength)
{
	Uint8 prevR = 0xFF, prevG = 0xFF, prevB = 0xFF, prevA = 0xFF;
	SDL_GetTextureColorMod(tex, &prevR, &prevG, &prevB);
	SDL_GetTextureAlphaMod(tex, &prevA);

	mod.r = (Uint8)Utils::Lerp(255, mod.r, modStrength);
	mod.g = (Uint8)Utils::Lerp(255, mod.g, modStrength);
	mod.b = (Uint8)Utils::Lerp(255, mod.b, modStrength);

	SDL_SetTextureColorMod(tex, mod.r, mod.g, mod.b);
	SDL_SetTextureAlphaMod(tex, mod.a);
	DrawTexture(tex, dst);

	SDL_SetTextureColorMod(tex, prevR, prevG, prevB);
	SDL_SetTextureAlphaMod(tex, prevA);
}

void Renderer::DrawTexture(SDL_Texture* tex, const SDL_Rect& dst)
{
	SDL_RenderCopy(sdlRenderer, tex, nullptr, &dst);
}

void Renderer::DrawTexture(SDL_Texture* tex,
	const SDL_Rect& dst, SDL_Color mod,
	float modStrength)
{
	Uint8 prevR = 0xFF, prevG = 0xFF, prevB = 0xFF, prevA = 0xFF;
	SDL_GetTextureColorMod(tex, &prevR, &prevG, &prevB);
	SDL_GetTextureAlphaMod(tex, &prevA);

	mod.r = (Uint8)Utils::Lerp(255, mod.r, modStrength);
	mod.g = (Uint8)Utils::Lerp(255, mod.g, modStrength);
	mod.b = (Uint8)Utils::Lerp(255, mod.b, modStrength);

	SDL_SetTextureColorMod(tex, mod.r, mod.g, mod.b);
	SDL_SetTextureAlphaMod(tex, mod.a);
	DrawTexture(tex, dst);

	SDL_SetTextureColorMod(tex, prevR, prevG, prevB);
	SDL_SetTextureAlphaMod(tex, prevA);
}

void Renderer::FillRect(const SDL_FRect& r, SDL_Color c)
{
	SDL_SetRenderDrawColor(sdlRenderer, c.r, c.g, c.b, c.a);
	SDL_RenderFillRectF(sdlRenderer, &r);
}

SDL_Point Renderer::OutputSize() const
{
	SDL_Point p{ 0, 0 };
	SDL_GetRendererOutputSize(sdlRenderer, &p.x, &p.y);
	return p;
}


TexturePtr Renderer::LoadTextureOrPlaceholder(
	const std::string& path,
	int w, int h)
{
	TexturePtr texture = LoadTexture(path);
	if (!texture)
	{
		std::printf("Image at '%s' not found, using placeholder.\n", path.c_str());
		texture = CreatePlaceholderTexture(w, h);
	}
	return texture;
}

void Renderer::DrawLine(SDL_FPoint a, SDL_FPoint b, SDL_Color c)
{
	SDL_SetRenderDrawColor(sdlRenderer, c.r, c.g, c.b, c.a);
	SDL_RenderDrawLineF(sdlRenderer, a.x, a.y, b.x, b.y);
}

void Renderer::FillQuad(const SDL_FPoint p[4], SDL_Color c)
{
	SDL_Vertex v[4];
	for (int i = 0; i < 4; ++i)
	{
		v[i].position = p[i];
		v[i].color = c;
		v[i].tex_coord = { 0, 0 };
	}
	// two triangles
	const int idx[6] = { 0, 1, 2, 0, 2, 3 };
	SDL_RenderGeometry(sdlRenderer, nullptr, v, 4, idx, 6);
}

TexturePtr Renderer::CreateText(TTF_Font* font, 
	const std::string& text, 
	int& w, int& h)
{
	if (text.empty())
	{
		return nullptr;
	}

	w = h = 0;
	SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(),
		SDL_Color{ 255, 255, 255, 255 });
	if (!surface)
	{
		return nullptr;
	}

	w = surface->w;
	h = surface->h;
	SDL_Texture* texture = SDL_CreateTextureFromSurface(sdlRenderer, surface);
	SDL_FreeSurface(surface);
	return TexturePtr(texture);
}