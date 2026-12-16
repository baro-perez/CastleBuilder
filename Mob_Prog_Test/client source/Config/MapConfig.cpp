#include "MapConfig.h"
#include <pugixml.hpp>
#include <stdexcept>
#include <sstream>
#include <iostream>

MapConfig MapConfig::Load(const std::string& xmlPath)
{
	pugi::xml_document doc;
	pugi::xml_parse_result res = doc.load_file(xmlPath.c_str());
	if (!res)
	{
		throw std::runtime_error("Cannot load " + xmlPath + ": " + res.description());
	}

	auto node = doc.child("map");
	if (!node)
	{
		throw std::runtime_error("MapConfig: missing <map> element");
	}

	return Load(node);
}

MapConfig MapConfig::Load(const pugi::xml_node& node)
{
	MapConfig cfg;
	cfg.width = node.attribute("width").as_int();
	cfg.height = node.attribute("height").as_int();
	cfg.url = node.attribute("url").as_string();

	if (cfg.width <= 0 || cfg.height <= 0)
	{
		throw std::runtime_error("MapConfig: invalid map width/height");
	}

	auto cameraNode = node.child("camera");
	if (!cameraNode)
	{
		node.print(std::cout);
		throw std::runtime_error("MapConfig: missing <camera> element");
	}
	cfg.camera = CameraConfig::Load(cameraNode);

	auto gridNode = node.child("grid");
	if (!gridNode)
	{
		node.print(std::cout);
		throw std::runtime_error("MapConfig: missing <grid> element");
	}
	cfg.grid = GridConfig::Load(gridNode);
	

	return cfg;
}
