#pragma once
#include <Config/BuildingDef.h>
#include "GameState.h"

class GameState;

class Building
{
public:
	virtual void OnPlace(GameState& gameState);
	inline virtual void Update(GameState& gameState, float dTime) {}

	inline Building(int positionX, int positionY, std::shared_ptr<const BuildingDef> config) :
		positionX(positionX), positionY(positionY), config(config) {}

	virtual ~Building() = default;

protected:
	int positionX;
	int positionY;

private:
	std::shared_ptr<const BuildingDef> config;
};
