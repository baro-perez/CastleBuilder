#include "UIAssetsManager.h"

SDL_Texture* UiAssetsManager::LoadTexture(const std::string& file)
{
	auto it = textures.find(file);
	if (it != textures.end())
	{
		return it->second.get();
	}

	TexturePtr texture = renderer.LoadTexture(assetsDir + "img/" + file);
	if (!texture) std::printf("UI image '%s' not found.\n", file.c_str());
	SDL_Texture* raw = texture.get();
	textures[file] = std::move(texture);
	return raw;
}

std::map<int, FontPtr>& UiAssetsManager::GetFontPack(const std::string& ttfFile)
{
	auto it = fonts.find(ttfFile);
	if (it == fonts.end())
	{
		it = fonts.emplace(ttfFile, std::map<int, FontPtr>{}).first;
	}
	return it->second;
}

TTF_Font* UiAssetsManager::LoadFont(const std::string& ttfFile, int size)
{
	auto& fontPack = GetFontPack(ttfFile);
	auto it = fontPack.find(size);
	if (it != fontPack.end())
	{
		return it->second.get();
	}
	FontPtr font;
	font.reset(TTF_OpenFont((assetsDir + "img/fonts/" + ttfFile).c_str(), size));
	if (!font.get())
	{
		std::printf("Font '%s' not found.\n", ttfFile.c_str());
	}

	TTF_Font* raw = font.get();
	fontPack[size] = std::move(font);
	return raw;
}