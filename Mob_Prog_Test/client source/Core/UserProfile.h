#pragma once
#include <vector>
#include <string>
#include "FriendData.h"

class UserProfile
{
public:
	inline std::string GetName() { return name; }
	inline std::string GetAvatar() { return avatar; }
	inline std::vector<FriendData> GetFriends() { return friends; }

private:
	std::string name;
	std::string avatar;
	std::vector<FriendData> friends;
};