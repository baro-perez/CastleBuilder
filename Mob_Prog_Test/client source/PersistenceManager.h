#pragma once

#include <Core/Building.h>
#include <Core/GameState.h>
#include "Event.h"
#include <Config/Catalog.h>

class PersistenceManager
{
public:
	PersistenceManager(
		GameState& gameState,
		const Catalog& catalog,
		std::string savePath);

	inline ~PersistenceManager()
	{
		gameState.OnPlacedBuilding.Unsubscribe(placeSubscriptionId);
		gameState.OnDeletingBuilding.Unsubscribe(deleteSubscriptionId);
	}

	bool Save();
	void ReloadFromFile();

private:
	GameState& gameState;
	const Catalog& catalog;

	std::string savePath;
	pugi::xml_document doc;

	EventSubscriptionId placeSubscriptionId;
	EventSubscriptionId deleteSubscriptionId;

	bool silenced;

	void OnPlaceBuilding(int posX, int posY, const Building& building);
	void SetPlayerProfile(pugi::xml_node& root);
	void OnDeleteBuilding(int posX, int posY, const Building& building);

	pugi::xml_node GetRoot();
	pugi::xml_node FindBuilding(pugi::xml_node buildingsRoot, int posX, int posY);
};
