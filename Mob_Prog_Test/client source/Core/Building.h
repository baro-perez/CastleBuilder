#pragma once
#include <Config/BuildingDef.h>
#include "GameState.h"

class GameState;

class Building
{
public:
	inline virtual void OnPlace() {}
	inline virtual void Update(GameState& gameState, float dTime) {}

	inline Building(int positionX, int positionY) :
		positionX(positionX), positionY(positionY) {}

	virtual ~Building() = default;

protected:
	int positionX;
	int positionY;
};
