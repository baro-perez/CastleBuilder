#include "MapConfig.h"
#include <pugixml.hpp>
#include <stdexcept>

MapConfig MapConfig::Load(const std::string& xmlPath)
{
	pugi::xml_document doc;
	pugi::xml_parse_result res = doc.load_file(xmlPath.c_str());
	if (!res) throw std::runtime_error("Cannot load " + xmlPath + ": " + res.description());

	pugi::xml_node node = doc.child("map");
	if (!node) throw std::runtime_error(xmlPath + ": missing <map> element");

	MapConfig cfg;
	cfg.width = node.attribute("width").as_int();
	cfg.height = node.attribute("height").as_int();
	cfg.url = node.attribute("url").as_string();
	if (cfg.width <= 0 || cfg.height <= 0)
		throw std::runtime_error(xmlPath + ": invalid map width/height");
	return cfg;
}
