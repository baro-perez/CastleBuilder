#pragma once
#include "Building.h"
#include <Config/DecorationDef.h>
#include "UserProfile.h"

class Decoration : public Building
{
	public:
		const DecorationDef& config;

		inline Decoration(
			int positionX,
			int positionY,
			const DecorationDef& config) :
			Building(positionX, positionY),
			config(config) {}
		
		void OnPlace() override;
		void Update(GameState& gameState, float dTime) override;
};
