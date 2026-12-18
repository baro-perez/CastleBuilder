#pragma once
#include "WorkshopDef.h"
#include "DecorationDef.h"
#include <vector>
#include <memory>
#include <pugixml.hpp>

struct Catalog
{
public:
	static Catalog Load(const std::string& xmlPath);
	static Catalog Load(const pugi::xml_node& mapNode);

	std::shared_ptr<const BuildingDef> FindDef(std::string id) const;
	inline const std::vector<std::shared_ptr<const WorkshopDef>> GetWorkshops() const { return workshops; }
	inline const std::vector<std::shared_ptr<const DecorationDef>> GetDecorations() const { return decorations; }

private:
	std::vector<std::shared_ptr<const WorkshopDef>> workshops;
	std::vector<std::shared_ptr<const DecorationDef>> decorations;
};