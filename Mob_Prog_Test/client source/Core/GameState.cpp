#include "GameState.h"
#include "GameState.h"
#include "GameState.h"
#include <stdexcept>
#include "Building.h"
#include "Decoration.h"
#include "Workshop.h"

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

void GameState::CreateWorkshop(int posX, int posY, std::shared_ptr<const WorkshopDef> def)
{
	ThrowIfNotEmptyOrOob(posX, posY);
	PlaceBuilding(posX, posY, std::make_unique<Workshop>(posX, posY, def));
}

void GameState::CreateDecoration(int posX, int posY, std::shared_ptr<const DecorationDef> def)
{
	ThrowIfNotEmptyOrOob(posX, posY);
	PlaceBuilding(posX, posY, std::make_unique<Decoration>(posX, posY, def));
}

void GameState::PlaceBuilding(int posX, int posY, 
	std::unique_ptr<Building>&& newBuilding)
{
	auto [it, inserted] = buildings.emplace(std::make_pair(posX, posY), std::move(newBuilding));
	if (!inserted)
	{
		throw std::runtime_error("Couldn't insert new building");
	}

	auto& building = it->second;
	building->OnPlace(*this);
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
