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

		void Update(float dTime);

		void CreateBuilding(int posX, int posY, std::shared_ptr<const BuildingDef> config);
		inline UserProfile& GetUserProfile() const { return userProfile; }

		Event<int, int, const Building&> OnPlacingBuilding;
		Event<int, int, const Building&> OnPlacedBuilding;
		Event<int, int, const Building&> OnDeletingBuilding;
		Event<int, int> OnDeletedBuilding;

	private:
		void ThrowIfNotEmptyOrOob(int posX, int posY);
		bool InBounds(int posX, int posY);
		void PlaceBuilding(int posX, int posY, std::unique_ptr<Building>&& newBuilding);
		void DeleteBuilding(int posX, int posY);

		const MapConfig& config;
		UserProfile& userProfile;
		std::map<std::pair<int, int>, std::unique_ptr<Building>> buildings;

};