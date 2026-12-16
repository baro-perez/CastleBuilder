#pragma once
#include <UI/Panel.h>
#include <Core/UserProfile.h>

class FriendsPanel : public Panel
{
public:
	FriendsPanel(const UserProfile& userProfile);

private:
	const UserProfile& userProfile;
};