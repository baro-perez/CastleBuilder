#pragma once
#include <string>

class FriendData
{
public:
	FriendData(
		const std::string& name,
		const std::string& avatar)
		: name(name), avatar(avatar)
	{
	}

	inline std::string GetName() const { return name; }
	inline std::string GetAvatar() const { return avatar; }

private:
	std::string name;
	std::string avatar;
};