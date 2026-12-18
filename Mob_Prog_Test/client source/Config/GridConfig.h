#pragma once
#include <string>
#include <pugixml.hpp>
#include <SDL.h>

struct GridConfig
{
	SDL_Color linesColor;
	SDL_Color fillColor;
	SDL_Color ghostValidFillColor;
	SDL_Color ghostInvalidFillColor;
	SDL_Color selectedBuildingColor;

	int gridWidth = 0;
	int gridHeight = 0;

	float offsetX = 0;
	float offsetY = 0;

	float tileWidth = 0;
	float tileHeight = 0;

	static GridConfig Load(const std::string& xmlPath);
	static GridConfig Load(const pugi::xml_node& xmlNode);
};