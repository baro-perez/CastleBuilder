#pragma once
#include <Config/BuildingDef.h>
#include "GameState.h"

class GameState;

class Building
{
public:
	inline Building(int positionX, int positionY, std::shared_ptr<const BuildingDef> config) :
		positionX(positionX), positionY(positionY), config(config)
	{
	}
	virtual ~Building() = default;

	virtual void OnPlace(GameState& gameState);
	virtual void OnDelete(GameState& gameState);
	inline virtual void Update(GameState& gameState, float dTime) {}

	inline const BuildingDef GetConfig() const { return *config; }
	inline int GetPositionX() const { return positionX; }
	inline int GetPositionY() const { return positionY; }


protected:
	int positionX;
	int positionY;

private:
	std::shared_ptr<const BuildingDef> config;
};
