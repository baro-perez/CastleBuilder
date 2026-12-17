#pragma once
#include <SDL.h>
#include <string>
#include <map>
#include <GameInfrastructure/Renderer.h>

class UiAssetsManager
{
public:
	inline UiAssetsManager(
		Renderer& renderer, std::string assetsDir) :
	    renderer(renderer),
		assetsDir(assetsDir)
	{}

	SDL_Texture* LoadTexture(const std::string& file);
	TTF_Font* LoadFont(const std::string& ttfFile, int size);

	inline Renderer& GetRenderer() const { return renderer; }

private:
	std::map<int, FontPtr>& GetFontPack(const std::string& ttfFile);

	// Owned assets
	std::map<std::string, TexturePtr> textures;
	std::map<std::string, std::map<int, FontPtr>> fonts;

	Renderer& renderer;
	std::string assetsDir;
};