#pragma once
#include <SDL.h>
#include <memory>
#include <string>
#include <SDL_ttf.h>

struct TextureDeleter
{
	void operator()(SDL_Texture* t) const { if (t) SDL_DestroyTexture(t); }
};
using TexturePtr = std::unique_ptr<SDL_Texture, TextureDeleter>;

struct FontDeleter
{
	void operator()(TTF_Font* font) const { if (font) TTF_CloseFont(font); }
};
using FontPtr = std::unique_ptr<TTF_Font, FontDeleter>;

// Thin wrapper over SDL's window + renderer
class Renderer
{
public:
	Renderer(const char* title, int width, int height);
	~Renderer();
	Renderer(const Renderer&) = delete;
	Renderer& operator=(const Renderer&) = delete;

	// Move constructor
	Renderer(Renderer&& other) noexcept :
		window(other.window),
		sdlRenderer(other.sdlRenderer)
	{
		other.window = nullptr;
		other.sdlRenderer = nullptr;
	}

	void BeginFrame();
	void EndFrame();

	// returns empty on failure
	TexturePtr LoadTexture(const std::string& path);
	// Checkerboard used when an image can't be loaded.
	TexturePtr CreatePlaceholderTexture(int w, int h);

	// Does LoadTexture, if it fails, does CreatePlaceholderTexture
	TexturePtr LoadTextureOrPlaceholder(
		const std::string& path,
		int w, int h);

	void DrawTexture(SDL_Texture* tex, const SDL_FRect& dst);
	void DrawTexture(SDL_Texture* tex, const SDL_FRect& dst,
		SDL_Color modulateColor, float modulateStrength = 1.0f);
	void DrawTexture(SDL_Texture* tex, const SDL_Rect& dst);
	void DrawTexture(SDL_Texture* tex, const SDL_Rect& dst, 
		SDL_Color modulateColor, float modulateStrength = 1.0f);

	void FillRect(const SDL_FRect& r, SDL_Color c);
	void DrawLine(SDL_FPoint a, SDL_FPoint b, SDL_Color c);
	void FillQuad(const SDL_FPoint p[4], SDL_Color c);
	TexturePtr CreateText(TTF_Font* font, 
		const std::string& text,
		int& w, int& h);

	SDL_Point OutputSize() const;

private:
	SDL_Window* window = nullptr;
	SDL_Renderer* sdlRenderer = nullptr;
};