#pragma once
#include <map>
#include <memory>
#include "UserProfile.h"
#include <Config/DecorationDef.h>
#include <Config/WorkshopDef.h>
#include <Config/MapConfig.h>

class Building;

class GameState
{
	public:
		GameState(const MapConfig& config, UserProfile& userProfile);
		~GameState();

		void Update(float dTime);

		void CreateWorkshop(int posX, int posY, std::shared_ptr<const WorkshopDef> config);
		void CreateDecoration(int posX, int posY, std::shared_ptr<const DecorationDef> config);

		inline UserProfile& GetUserProfile() const { return userProfile; }

	private:
		void ThrowIfNotEmptyOrOob(int posX, int posY);
		bool InBounds(int posX, int posY);
		void PlaceBuilding(int posX, int posY, std::unique_ptr<Building>&& newBuilding);

		const MapConfig& config;
		UserProfile& userProfile;
		std::map<std::pair<int, int>, std::unique_ptr<Building>> buildings;

};