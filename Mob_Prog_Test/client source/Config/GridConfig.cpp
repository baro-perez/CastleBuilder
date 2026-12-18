#include "GridConfig.h"
#include <pugixml.hpp>
#include <stdexcept>
#include <sstream>
#include <Utils.h>

GridConfig GridConfig::Load(const std::string& xmlPath)
{
	pugi::xml_document doc;
	pugi::xml_parse_result res = doc.load_file(xmlPath.c_str());
	if (!res)
	{
		throw std::runtime_error("Cannot load " + xmlPath + ": " + res.description());
	}

	auto node = doc.child("grid");
	if (!node)
	{
		throw std::runtime_error("GridConfig: missing <grid> element");
	}

	return Load(node);
}

GridConfig GridConfig::Load(const pugi::xml_node& node)
{
	GridConfig cfg;
	cfg.gridWidth = node.attribute("grid_width").as_int();
	cfg.gridHeight = node.attribute("grid_height").as_int();
	if (cfg.gridWidth <= 0 || cfg.gridHeight <= 0)
	{
		throw std::runtime_error("GridConfig: invalid grid width/height");
	}

	cfg.tileWidth = node.attribute("tile_width").as_float();
	cfg.tileHeight = node.attribute("tile_height").as_float();
	if (cfg.tileWidth <= 0 || cfg.tileHeight <= 0)
	{
		throw std::runtime_error("GridConfig: invalid tile width/height");
	}


	cfg.offsetX = node.attribute("offset_x").as_float();
	cfg.offsetY = node.attribute("offset_y").as_float();

	cfg.linesColor = Utils::Hex2SdlColor(node.attribute("color_lines").as_string());
	cfg.fillColor = Utils::Hex2SdlColor(node.attribute("color_fill").as_string());
	cfg.ghostValidFillColor = Utils::Hex2SdlColor(node.attribute("color_fill_ghost_valid").as_string());
	cfg.ghostInvalidFillColor = Utils::Hex2SdlColor(node.attribute("color_fill_ghost_invalid").as_string());
	cfg.selectedBuildingColor = Utils::Hex2SdlColor(node.attribute("color_selected_building").as_string());

	return cfg;
}
