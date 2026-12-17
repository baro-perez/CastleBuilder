#include "GameState.h"
#include <stdexcept>
#include "Building.h"
#include "Decoration.h"
#include "Workshop.h"

GameState::GameState(UserProfile& userProfile) :
	userProfile(userProfile) {}

GameState::~GameState() = default;

void GameState::Update(float dTime)
{
	for (auto& p : buildings)
	{
		p.second->Update(*this, dTime);
	}
}

void GameState::CreateWorkshop(int posX, int posY, const WorkshopDef& config)
{
	ThrowIfNotEmpty(posX, posY);
	buildings.emplace(
		std::make_pair(posX, posY),
		std::make_unique<Workshop>(posX, posY, config));
}

void GameState::CreateDecoration(int posX, int posY, const DecorationDef& config)
{
	ThrowIfNotEmpty(posX, posY);
	buildings.emplace(
		std::make_pair(posX, posY),
		std::make_unique<Decoration>(posX, posY, config));
}

void GameState::ThrowIfNotEmpty(int posX, int posY)
{
	if (buildings.find(std::make_pair(posX, posY)) != buildings.end())
	{
		throw std::runtime_error("Trying to place building on occupied slot");
	}
}
