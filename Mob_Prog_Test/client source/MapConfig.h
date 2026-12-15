#pragma once
#include <string>

struct MapConfig
{
	int width = 0;
	int height = 0;
	std::string url;

	// Throws std::runtime_error if the file is missing or malformed.
	static MapConfig Load(const std::string& xmlPath);
};
