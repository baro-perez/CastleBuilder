#pragma once
#include "BuildingDef.h"
#include <pugixml.hpp>

struct WorkshopDef : public BuildingDef
{
	float coinsGen = 1.0f;

	static WorkshopDef Load(const std::string& xmlPath);
	static WorkshopDef Load(const pugi::xml_node& node);
};