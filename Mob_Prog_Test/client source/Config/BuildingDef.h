#pragma once
#include <string>

struct BuildingDef
{
	std::string id;
	std::string name;
	std::string description;
	std::string image;
	int cost = 0;
	int exp = 0;
	int minLevel = 0;

	// Force polymorphic
	virtual ~BuildingDef() = default;
};