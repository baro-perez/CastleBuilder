#include "DecorationDef.h"
#include <stdexcept>

DecorationDef DecorationDef::Load(const std::string& xmlPath)
{
	pugi::xml_document doc;
	pugi::xml_parse_result res = doc.load_file(xmlPath.c_str());
	if (!res)
	{
		throw std::runtime_error("Cannot load " + xmlPath + ": " + res.description());
	}

	auto node = doc.child("decoration");
	if (!node)
	{
		throw std::runtime_error("DecorationDef: missing <decoration> element");
	}

	return Load(node);
}

DecorationDef DecorationDef::Load(const pugi::xml_node& node)
{
	DecorationDef def;
	def.id = node.attribute("id").as_string();
	def.name = node.attribute("name").as_string();
	def.image = node.attribute("img").as_string();
	def.description = node.attribute("description").as_string();
	def.cost = node.attribute("cost").as_int();
	def.exp = node.attribute("exp").as_int();
	def.minLevel = node.attribute("min_level").as_int();
	def.hapiness = node.attribute("happiness").as_int();
	return def;
}
