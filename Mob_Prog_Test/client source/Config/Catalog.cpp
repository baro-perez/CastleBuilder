#include "Catalog.h"
#include <stdexcept>

Catalog Catalog::Load(const std::string& xmlPath)
{
	pugi::xml_document doc;
	pugi::xml_parse_result res = doc.load_file(xmlPath.c_str());
	if (!res)
	{
		throw std::runtime_error("Cannot load " + xmlPath + ": " + res.description());
	}

	auto node = doc.child("catalog");
	if (!node)
	{
		throw std::runtime_error("Catalog: missing <catalog> element");
	}

	return Load(node);
}

Catalog Catalog::Load(const pugi::xml_node& node)
{
	Catalog catalog;
	for (auto child : node)
	{
		auto tag = child.name();
		if (!std::strcmp(tag, "workshop"))
		{
			catalog.workshops.push_back(std::make_shared<WorkshopDef>(WorkshopDef::Load(child)));
		}
		else if (!std::strcmp(tag, "decoration"))
		{
			catalog.decorations.push_back(std::make_shared< DecorationDef>(DecorationDef::Load(child)));
		}
		else
		{
			fprintf(stderr, "Unkown catalog element: %s", child.name());
		}
	}

	return catalog;
}

std::shared_ptr<const BuildingDef> Catalog::FindDef(std::string id) const
{
	for (const auto& def : workshops)
	{
		if (def->id == id)
		{
			return def;
		}
	}

	for (const auto& def : decorations)
	{
		if (def->id == id)
		{
			return def;
		}
	}

	return nullptr;
}
