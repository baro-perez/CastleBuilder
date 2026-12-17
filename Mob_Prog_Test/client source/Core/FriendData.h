#pragma once

struct FriendData
{
public:
	FriendData(const UserProfile& profile) : profile(profile) {}
	inline const UserProfile& GetProfile() const { profile; }

private:
	UserProfile profile;
};