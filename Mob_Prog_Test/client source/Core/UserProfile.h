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
	inline int GetHapiness() const { return hapiness; }
	inline int GetExp() const { return exp; }
	inline int GetLevel() const { return level; }

private:
	std::string name;
	std::string avatar;
	std::vector<FriendData> friends;
	int coins = 100;
	int hapiness = 65;
	int exp = 0;
	int level = 0;
};