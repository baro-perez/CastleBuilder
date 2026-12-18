#pragma once
#include <UI/Panel.h>
#include <Core/UserProfile.h>
#include <UI/UiAssetsManager.h>
#include <Ui/Label.h>

class UserProfileWidget : public Panel
{
public:
	UserProfileWidget(
		const UserProfile& userProfile,
		UiAssetsManager& assetsManager);

	bool Update(float dTime, const Input& input, bool inputBlocked) override;

private:
	const UserProfile& userProfile;

	void Build(UiAssetsManager& assetsManager);

	Label* levelLabel;
};