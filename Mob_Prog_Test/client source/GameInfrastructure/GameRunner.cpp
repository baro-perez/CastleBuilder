#include "GameRunner.h"
#include <SDL_keycode.h>
#include <utility>

GameRunner::GameRunner(
	IGame* game,
	Renderer* renderer, 
	Input* input)
	: 
	renderer(renderer),
	input(input),
	game(game)
{
}

int GameRunner::Run()
{
	while (running)
	{
		input->BeginFrame();
		SDL_Event e;
		while (SDL_PollEvent(&e))
		{
			if (e.type == SDL_QUIT)
			{
				running = false;
			}
			if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)
			{
				running = false;
			}
			input->HandleEvent(e);
		}

		game->Update();
		renderer->BeginFrame();
		game->Render();
		renderer->EndFrame();
	}
	return 0;
}