#pragma once
#include "Renderer.h"
#include "Input.h"
#include "IGame.h"

class GameRunner
{
public:
	GameRunner(
		IGame* game,
		Renderer* renderer,
		Input* input);
	int Run();

private:
	Renderer* renderer;
	Input* input;
	bool running = true;
	IGame* game;
};