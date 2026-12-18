#pragma once
#include <map>
#include <memory>
#include "UserProfile.h"
#include <Config/BuildingDef.h>
#include <Config/MapConfig.h>
#include <Event.h>

class Building;

class GameState
{
	public:
		GameState(const MapConfig& config, UserProfile& userProfile);
		~GameState();

		inline UserProfile& GetUserProfile() const { return userProfile; }

		void Update(float dTime);

		Building* CreateBuilding(int posX, int posY,
			std::shared_ptr<const BuildingDef> config,
			bool silenced = false);
		void DeleteBuilding(int posX, int posY);

		bool CanPlaceAtLocation(int posX, int posY);

		Event<int, int, const Building&> OnPlacingBuilding;
		Event<int, int, const Building&> OnPlacedBuilding;
		Event<int, int, const Building&> OnDeletingBuilding;
		Event<int, int> OnDeletedBuilding;

	private:
		void ThrowIfNotEmptyOrOob(int posX, int posY);
		bool InBounds(int posX, int posY);
		Building* PlaceBuilding(
			int posX, int posY, 
			std::unique_ptr<Building>&& newBuilding,
			bool silenced = false);

		const MapConfig& config;
		UserProfile& userProfile;
		std::map<std::pair<int, int>, std::unique_ptr<Building>> buildings;

};