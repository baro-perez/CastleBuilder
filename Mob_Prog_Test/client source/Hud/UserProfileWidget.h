#pragma once
#include <UI/Panel.h>
#include <Core/UserProfile.h>

class UserProfileWidget : public Panel
{
public:
	UserProfileWidget(const UserProfile& userProfile);

private:
	const UserProfile& userProfile;
};