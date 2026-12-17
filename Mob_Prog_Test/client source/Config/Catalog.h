#pragma once
#include "WorkshopDef.h"
#include "DecorationDef.h"
#include <vector>
#include <pugixml.hpp>

struct Catalog
{
public:
	static Catalog Load(const std::string& xmlPath);
	static Catalog Load(const pugi::xml_node& mapNode);

	inline const std::vector<WorkshopDef> GetWorkshops() const { return workshops; }
	inline const std::vector<DecorationDef> GetDecorationDef() const { return decorations; }

private:
	std::vector<WorkshopDef> workshops;
	std::vector<DecorationDef> decorations;
};