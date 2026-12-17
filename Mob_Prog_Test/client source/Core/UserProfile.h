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

private:
	std::string name;
	std::string avatar;
	std::vector<FriendData> friends;
};