#include "Renderer.h"
#include <SDL_image.h>
#include <stdexcept>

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
	renderer = SDL_CreateRenderer(window, -1,
		SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	if (!renderer)
	{
		renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
	}
	if (!renderer)
	{
		throw std::runtime_error(SDL_GetError());
	}

	if (SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND) != 0)
	{
		auto err = SDL_GetError();
		throw std::runtime_error(err);
	}
}

Renderer::~Renderer()
{
	if (renderer)
	{
		SDL_DestroyRenderer(renderer);
	}
	if (window)
	{
		SDL_DestroyWindow(window);
	}
}

void Renderer::BeginFrame()
{
	SDL_SetRenderDrawColor(renderer, 0x20, 0x20, 0x30, 0xFF);
	SDL_RenderClear(renderer);
}

void Renderer::EndFrame()
{
	SDL_RenderPresent(renderer);
}

TexturePtr Renderer::LoadTexture(const std::string& path)
{
	return TexturePtr(IMG_LoadTexture(renderer, path.c_str()));
}

TexturePtr Renderer::CreatePlaceholderTexture(int w, int h)
{
	SDL_Texture* tex = SDL_CreateTexture(renderer,
		SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, w, h);
	if (!tex)
	{
		return nullptr;
	}

	SDL_SetRenderTarget(renderer, tex);

	// Create checkerboard
	constexpr int kCell = 64;
	for (int y = 0; y < h; y += kCell)
	{
		for (int x = 0; x < w; x += kCell)
		{
			bool a = ((x / kCell) + (y / kCell)) % 2 == 0;
			SDL_SetRenderDrawColor(renderer, a ? 140 : 120, a ? 190 : 170, 90, 255);
			SDL_Rect r{ x, y, kCell, kCell };
			SDL_RenderFillRect(renderer, &r);
		}
	}

	SDL_SetRenderTarget(renderer, nullptr);
	return TexturePtr(tex);
}

void Renderer::DrawTexture(SDL_Texture* tex, const SDL_FRect& dst)
{
	SDL_RenderCopyF(renderer, tex, nullptr, &dst);
}

void Renderer::FillRect(const SDL_FRect& r, SDL_Color c)
{
	SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
	SDL_RenderFillRectF(renderer, &r);
}

SDL_Point Renderer::OutputSize() const
{
	SDL_Point p{ 0, 0 };
	SDL_GetRendererOutputSize(renderer, &p.x, &p.y);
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
	return TexturePtr(IMG_LoadTexture(renderer, path.c_str()));
}