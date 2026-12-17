#pragma once
#include "BuildingDef.h"
#include <pugixml.hpp>

struct DecorationDef : public BuildingDef
{
	int hapiness = 1;

	static DecorationDef Load(const std::string& xmlPath);
	static DecorationDef Load(const pugi::xml_node& node);
};