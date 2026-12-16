#pragma once
#include <pugixml.hpp>
#include "CameraConfig.h"
#include "GridConfig.h"

struct MapConfig
{
	CameraConfig camera;
	GridConfig grid;

	int width = 0;
	int height = 0;
	std::string url;

	static MapConfig Load(const std::string& xmlPath);
	static MapConfig Load(const pugi::xml_node& mapNode);
};