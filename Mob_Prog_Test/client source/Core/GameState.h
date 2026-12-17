#pragma once
#include <map>
#include <memory>
#include "UserProfile.h"
#include <config/DecorationDef.h>
#include <config/WorkshopDef.h>

class Building;

class GameState
{
	public:
		GameState(UserProfile& userProfile);
		~GameState();

		void Update(float dTime);

		void CreateWorkshop(int posX, int posY, const WorkshopDef& config);
		void CreateDecoration(int posX, int posY, const DecorationDef& config);

		inline UserProfile& GetUserProfile() const { return userProfile; }

	private:
		void ThrowIfNotEmpty(int posX, int posY);
		UserProfile& userProfile;
		std::map<std::pair<int, int>, std::unique_ptr<Building>> buildings;

};