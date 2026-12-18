#pragma once
#include <vector>
#include <string>
#include "FriendData.h"

class UserProfile
{
public:
	UserProfile(
		const std::string& name,
		const std::string& avatar,
		const std::vector<FriendData>& friends = {})
		: name(name), avatar(avatar), friends(friends)
	{
	}

	inline std::string GetName() const { return name; }
	inline std::string GetAvatar() const { return avatar; }
	inline std::vector<FriendData> GetFriends() const { return friends; }

	inline int GetCoins() const { return coins; }
	inline int GetHappiness() const { return happiness; }
	inline int GetExp() const { return exp; }
	inline int GetLevel() const { return level; }

	void GainCoins(int coins);
	void GainExp(int exp);
	void GainHappiness(int happiness);

	inline void SetState(
		int coins,
		int happiness,
		int exp,
		int level)
	{
		this->coins = coins;
		this->happiness = happiness;
		this->exp = exp;
		this->level = level;
	}

private:
	std::string name;
	std::string avatar;
	std::vector<FriendData> friends;
	int coins = 500;
	int happiness = 0;
	int exp = 0;
	int level = 0;
};