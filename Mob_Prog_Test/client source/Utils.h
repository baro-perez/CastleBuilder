#pragma once
#include <SDL.h>
#include <string>
#include <cmath>

namespace Utils
{
	SDL_Color Hex2SdlColor(std::string input);

	inline float Lerp(float a, float b, float t)
	{
		return a + (b - a) * t;
	}

	inline int Lerp(int a, int b, float t)
	{
		return (int)std::round(a + (b - a) * t);
	}

	template<typename... Args>
	std::string Format(const char* fmt, Args... args)
	{
		// Calculate required buffer size (excluding null terminator)
		int size = std::snprintf(nullptr, 0, fmt, args...);
		if (size <= 0)
		{
			return "";
		}

		// Allocate string of exact size and write formatted output
		std::string result(size, '\0');
		std::snprintf(&result[0], size + 1, fmt, args...);
		return result;
	}
};