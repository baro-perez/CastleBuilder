#pragma once
#include <SDL.h>
#include <string>

namespace Utils
{
	SDL_Color Hex2SdlColor(std::string input);

	inline float Lerp(float a, float b, float t)
	{
		return a + (b - a) * t;
	}

	inline int Lerp(int a, int b, float t)
	{
		return a + (b - a) * t;
	}
};