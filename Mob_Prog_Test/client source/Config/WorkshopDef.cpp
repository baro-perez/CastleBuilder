#include "WorkshopDef.h"
#include <stdexcept>

WorkshopDef WorkshopDef::Load(const std::string& xmlPath)
{
	pugi::xml_document doc;
	pugi::xml_parse_result res = doc.load_file(xmlPath.c_str());
	if (!res)
	{
		throw std::runtime_error("Cannot load " + xmlPath + ": " + res.description());
	}

	auto node = doc.child("workshop");
	if (!node)
	{
		throw std::runtime_error("WorkshopDef: missing <workshop> element");
	}

	return Load(node);
}

WorkshopDef WorkshopDef::Load(const pugi::xml_node& node)
{
	WorkshopDef def;
	def.id = node.attribute("id").as_string();
	def.name = node.attribute("name").as_string();
	def.image = node.attribute("img").as_string();
	def.description = node.attribute("description").as_string();
	def.cost = node.attribute("cost").as_int();
	def.exp = node.attribute("exp").as_int();
	def.minLevel = node.attribute("min_level").as_int();
	def.coinsGen = node.attribute("coin_gen").as_float();
	return def;
}
