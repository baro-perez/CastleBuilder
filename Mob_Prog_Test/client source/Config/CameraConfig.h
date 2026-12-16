#pragma once
#include <vector>
#include <string>
#include <pugixml.hpp>

struct CameraConfig
{
	std::vector<float> zoomLevels;
	int initialZoomLevel = 0;

	static CameraConfig Load(const std::string& xmlPath);
	static CameraConfig Load(const pugi::xml_node& xmlNode);
};