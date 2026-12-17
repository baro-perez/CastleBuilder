#include "GameRunner.h"
#include <SDL_keycode.h>
#include <utility>

GameRunner::GameRunner(Renderer&& renderer) : 
	renderer(std::move(renderer))
{
}

int GameRunner::Run()
{
	Uint64 lastTicks = 0;
	while (running)
	{
		const Uint64 now = SDL_GetTicks64();
		const float dTime = (now - lastTicks) / 1000.0f;
		lastTicks = now;

		input.BeginFrame();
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
			input.HandleEvent(e);
		}

		game->Update(dTime);
		renderer.BeginFrame();
		game->Render();
		renderer.EndFrame();
	}
	return 0;
}