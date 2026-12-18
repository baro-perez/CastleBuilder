#pragma once

#include <View/MapSelectController.h>
#include <View/GhostController.h>

class PersistenceManager
{
public:
	enum Mode { Normal, Ghost, Popup };

	PersistenceManager(GameState& gameState);
	inline ~PersistenceManager()
	{
		gameState.OnPlacedBuilding.Unsubscribe(placeSubscriptionId);
		gameState.OnDeletingBuilding.Unsubscribe(deleteSubscriptionId);
	}

	void ReloadFromFile();

private:
	GameState& gameState;
	EventSubscriptionId placeSubscriptionId;
	EventSubscriptionId deleteSubscriptionId;

	bool silenced;

	void OnPlaceBuilding(int posX, int posY, const Building& building);
	void OnDeleteBuilding(int posX, int posY, const Building& building);
};
