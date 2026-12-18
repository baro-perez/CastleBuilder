#include "PersistenceManager.h"

PersistenceManager::PersistenceManager(GameState& gameState) :
	gameState(gameState),
	placeSubscriptionId(gameState.OnPlacedBuilding.Subscribe(
		std::bind(&PersistenceManager::OnPlaceBuilding, this,
			std::placeholders::_1,
			std::placeholders::_2,
			std::placeholders::_3)
	)),
	deleteSubscriptionId(gameState.OnDeletingBuilding.Subscribe(
		std::bind(&PersistenceManager::OnDeleteBuilding, this,
			std::placeholders::_1,
			std::placeholders::_2,
			std::placeholders::_3)
	))
{}

void PersistenceManager::ReloadFromFile()
{
	silenced = true;

	//TODO read from XML

	silenced = false;
}

void PersistenceManager::OnPlaceBuilding(int posX, int posY, const Building & building)
{
	if (silenced)
	{
		return;
	}
	//TODO write to XML
}

void PersistenceManager::OnDeleteBuilding(int posX, int posY, const Building& building)
{
	if (silenced)
	{
		return;
	}
	//TODO write to XML
}
