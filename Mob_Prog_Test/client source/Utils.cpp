#include "Utils.h"
#include <stdexcept>

namespace Utils
{
	SDL_Color Utils::Hex2SdlColor(std::string input)
	{
		auto str = input;
		if (str[0] == '#')
		{
			str.erase(0, 1);
		}

		if (str.size() == 6)
		{
			unsigned long value = stoul(str, nullptr, 16);

			SDL_Color color;
			color.r = (value >> 16) & 0xff;
			color.g = (value >> 8) & 0xff;
			color.b = (value >> 0) & 0xff;
			color.a = 0xff;
			return color;
		}
		else if (str.size() == 8)
		{
			unsigned long value = stoul(str, nullptr, 16);

			SDL_Color color;
			color.r = (value >> 24) & 0xff;
			color.g = (value >> 16) & 0xff;
			color.b = (value >> 8) & 0xff;
			color.a = (value >> 0) & 0xff;
			return color;
		}
		else
		{
			throw std::runtime_error("Invalid color string: " + input);
		}
	}
}