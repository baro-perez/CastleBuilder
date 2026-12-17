#pragma once
#include "Building.h"
#include <Config/WorkshopDef.h>
#include "UserProfile.h"

class Workshop : public Building
{
public:
	std::shared_ptr<const WorkshopDef> config;

	inline Workshop(
		int positionX,
		int positionY,
		std::shared_ptr<const WorkshopDef> config) :
		Building(positionX, positionY, config),
		config(config)
	{
	}

	void OnPlace(GameState& gameState) override;
	void Update(GameState& gameState, float dTime) override;

private:
	float timeAccumulator = 0;
};