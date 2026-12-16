#include "CameraConfig.h"
#include <pugixml.hpp>
#include <stdexcept>
#include <sstream>

CameraConfig CameraConfig::Load(const std::string& xmlPath)
{
	pugi::xml_document doc;
	pugi::xml_parse_result res = doc.load_file(xmlPath.c_str());
	if (!res)
	{
		throw std::runtime_error("Cannot load " + xmlPath + ": " + res.description());
	}

	auto node = doc.child("camera");
	if (!node)
	{
		throw std::runtime_error("CameraConfig: missing <camera> element");
	}

	return Load(node);
}

CameraConfig CameraConfig::Load(const pugi::xml_node& node)
{
	CameraConfig cfg;
	auto zoomLevelsStr = node.attribute("zoom_levels").as_string();
	if (zoomLevelsStr)
	{
		std::stringstream ss(zoomLevelsStr);
		std::string value;

		while (std::getline(ss, value, ','))
		{
			float zoomLevel = std::stof(value);
			if (zoomLevel <= 0)
			{
				throw std::runtime_error("CameraConfig: negative zoom level");
			}
			cfg.zoomLevels.push_back(zoomLevel);
		}
	}

	cfg.initialZoomLevel = node.attribute("initial_zoom_level").as_int();
	return cfg;
}
