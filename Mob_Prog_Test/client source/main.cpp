#include <SDL.h>
#include <SDL_image.h>
#include <cstdio>
#include <exception>
#include "GameInfrastructure/GameRunner.h"
#include "GameInfrastructure/Renderer.h"
#include "GameInfrastructure/IGame.h"
#include "CastleBuilderGame.h"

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
		std::fprintf(stderr, "SDL_Init failed: %s\n",
			"SDL_image could not initialize JPEG support: " +
			std::string(IMG_GetError()));
	}

	if ((initMask & IMG_INIT_PNG) == 0)
	{
		std::fprintf(stderr, "SDL_Init failed: %s\n",
			"SDL_image could not initialize PNG support: " +
			std::string(IMG_GetError()));
	}

	int result = 0;
	try
	{
		auto renderer = Renderer("CastleBuilder", 1024, 768);
		auto input = Input();
		auto game = CastleBuilderGame(&renderer, &input);
		result = GameRunner(&game, &renderer, &input).Run();
	}
	catch (const std::exception& ex)
	{
		std::fprintf(stderr, "Fatal error: %s\n", ex.what());
		result = 1;
	}

	IMG_Quit();
	SDL_Quit();
	return result;
}
