#pragma once
#include <SDL.h>
#include <string>

class Utils
{
public:
	static SDL_Color Hex2SdlColor(std::string input);
};