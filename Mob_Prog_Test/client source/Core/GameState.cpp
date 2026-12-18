#include "GameState.h"
#include "GameState.h"
#include "GameState.h"
#include <stdexcept>
#include "Building.h"
#include "Decoration.h"
#include "Workshop.h"
#include <Config/DecorationDef.h>
#include <Config/WorkshopDef.h>

GameState::GameState(const MapConfig& config, UserProfile& userProfile) :
	userProfile(userProfile), config(config) {}

GameState::~GameState() = default;

void GameState::Update(float dTime)
{
	for (auto& p : buildings)
	{
		p.second->Update(*this, dTime);
	}
}

Building* GameState::CreateBuilding(
	int posX, int posY,
	std::shared_ptr<const BuildingDef> def,
	bool silenced)
{
	ThrowIfNotEmptyOrOob(posX, posY);

	if (def == nullptr)
	{
		throw std::runtime_error("Trying to build from nullptr");
	}
	else if (auto workshopDef = std::dynamic_pointer_cast<const WorkshopDef>(def))
	{
		return PlaceBuilding(posX, posY, std::make_unique<Workshop>(posX, posY, workshopDef));
	}
	else if (auto decorationDef = std::dynamic_pointer_cast<const DecorationDef>(def))
	{
		return PlaceBuilding(posX, posY, std::make_unique<Decoration>(posX, posY, decorationDef));
	}
	else
	{
		throw std::runtime_error("Unsupported BuildingDef type");
	}
}

Building* GameState::PlaceBuilding(int posX, int posY,
	std::unique_ptr<Building>&& newBuilding,
	bool silenced)
{
	auto [it, inserted] = buildings.emplace(std::make_pair(posX, posY), std::move(newBuilding));
	if (!inserted)
	{
		throw std::runtime_error("Couldn't insert new building");
	}

	auto& building = it->second;

	OnPlacingBuilding.Invoke(posX, posY, *building);
	// if silenced, don't run gameplay (for reloads)
	if (!silenced)
	{
		building->OnPlace(*this);
	}
	OnPlacedBuilding.Invoke(posX, posY, *building);

	return building.get();
}

void GameState::DeleteBuilding(int posX, int posY)
{
	auto it = buildings.find(std::make_pair(posX, posY));
	if (it == buildings.end())
	{
		throw std::runtime_error("Trying to delete building at empty space");
	}

	auto& building = it->second;
	OnDeletingBuilding.Invoke(posX, posY, *building);
	building->OnDelete(*this);
	buildings.erase(it);
	OnDeletedBuilding.Invoke(posX, posY);
}

bool GameState::CanPlaceAtLocation(int posX, int posY)
{
	return InBounds(posX, posY) &&
		buildings.find(std::make_pair(posX, posY)) == buildings.end();
}

void GameState::ThrowIfNotEmptyOrOob(int posX, int posY)
{
	if (!InBounds(posX, posY))
	{
		throw std::runtime_error("Trying to place building out of bounds");
	}

	if (buildings.find(std::make_pair(posX, posY)) != buildings.end())
	{
		throw std::runtime_error("Trying to place building on occupied slot");
	}
}

bool GameState::InBounds(int posX, int posY)
{
	return posX >= 0 && posY >= 0 && posX < config.width && posY < config.height;
}
