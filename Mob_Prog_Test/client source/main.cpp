#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <cstdio>
#include <exception>
#include "GameInfrastructure/GameRunner.h"
#include "GameInfrastructure/Renderer.h"
#include "CastleBuilderGame.h"

std::unique_ptr<GameRunner> CreateGameRunner();

int main(int, char**)
{
	if (SDL_Init(SDL_INIT_VIDEO) != 0)
	{
		std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
		return 1;
	}

	int initMask = IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);

	if ((initMask & IMG_INIT_JPG) == 0)
	{
		std::fprintf(stderr, "IMG_Init failed: %s\n",
			("SDL_image could not initialize JPEG support: " +
			std::string(IMG_GetError())).c_str());
	}

	if ((initMask & IMG_INIT_PNG) == 0)
	{
		std::fprintf(stderr, "IMG_Init failed: %s\n",
			("SDL_image could not initialize PNG support: " +
			std::string(IMG_GetError())).c_str());
	}
	if (TTF_Init() != 0)
	{
		std::fprintf(stderr, "TTF_Init failed: %s\n", TTF_GetError());
		return 1;
	}

	int result = 0;
	try
	{
		result = CreateGameRunner()->Run();
	}
	catch (const std::exception& ex)
	{
		std::fprintf(stderr, "Fatal error: %s\n", ex.what());
		result = 1;
	}

	IMG_Quit();
	TTF_Quit();
	SDL_Quit();
	return result;
}

std::unique_ptr<GameRunner> CreateGameRunner()
{
	// Get assets dir
	char* baseDir = SDL_GetBasePath();
	std::string assetsDir = baseDir ? baseDir : "./";
	SDL_free(baseDir);

	auto mapConfig = MapConfig::Load(assetsDir + "config/map.xml");

	auto zoomFactor = mapConfig.camera.zoomLevels[0];
	auto gameRunner = std::make_unique<GameRunner>(
		Renderer("CastleBuilder", 
			(int)std::floor(mapConfig.width * zoomFactor),
			(int)std::floor(mapConfig.height * zoomFactor))
		);
	gameRunner->SetGame(std::make_unique<CastleBuilderGame>(
		gameRunner->GetRenderer(),
		gameRunner->GetInput(),
		assetsDir,
		std::move(mapConfig)));

	return gameRunner;
}
