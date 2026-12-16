#pragma once
#include "Renderer.h"
#include "Input.h"
#include "IGame.h"

class GameRunner
{
public:
	GameRunner(Renderer&& renderer);
	int Run();

	inline Input& GetInput() { return input; }
	inline Renderer& GetRenderer() { return renderer; }
	inline const void SetGame(std::unique_ptr<IGame>&& g)
	{
		game = std::move(g);
	}

private:
	Renderer renderer;
	Input input;
	bool running = true;
	std::unique_ptr<IGame> game;
};