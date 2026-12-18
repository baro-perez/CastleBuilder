#pragma once
#include "Building.h"
#include <Config/DecorationDef.h>
#include "UserProfile.h"

class Decoration : public Building
{
public:
	std::shared_ptr<const DecorationDef> config;

	inline Decoration(
		int positionX,
		int positionY,
		std::shared_ptr<const DecorationDef> config) :
		Building(positionX, positionY, config),
		config(config)
	{
	}

	void OnPlace(GameState& gameState) override;
	void OnDelete(GameState& gameState) override;
	void Update(GameState& gameState, float dTime) override;
};
