#pragma once
#include <string>

class FriendData
{
public:
	FriendData(
		const std::string& name,
		const std::string& avatar,
		int level) :
		name(name),
		avatar(avatar),
		level(level)
	{
	}

	inline std::string GetName() const { return name; }
	inline int GetLevel() const { return level; }
	inline std::string GetAvatar() const { return avatar; }

private:
	std::string name;
	std::string avatar;
	int level;
};