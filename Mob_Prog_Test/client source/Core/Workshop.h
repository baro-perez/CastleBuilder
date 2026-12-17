#pragma once
#include "Building.h"
#include <Config/WorkshopDef.h>
#include "UserProfile.h"

class Workshop : public Building
{
	public:
		const WorkshopDef& config;

		inline Workshop(
			int positionX,
			int positionY, 
			const WorkshopDef& config) :
			Building(positionX, positionY),
			config(config) {}
		
		void OnPlace() override;
		void Update(GameState& gameState, float dTime) override;
};