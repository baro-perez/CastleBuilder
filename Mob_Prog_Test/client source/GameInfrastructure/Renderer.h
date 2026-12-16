#pragma once
#include <SDL.h>
#include <memory>
#include <string>

struct TextureDeleter
{
	void operator()(SDL_Texture* t) const { if (t) SDL_DestroyTexture(t); }
};
using TexturePtr = std::unique_ptr<SDL_Texture, TextureDeleter>;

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
	void FillRect(const SDL_FRect& r, SDL_Color c);
	void DrawLine(SDL_FPoint a, SDL_FPoint b, SDL_Color c);
	void FillQuad(const SDL_FPoint p[4], SDL_Color c);

	SDL_Point OutputSize() const;

private:
	SDL_Window* window = nullptr;
	SDL_Renderer* sdlRenderer = nullptr;
};