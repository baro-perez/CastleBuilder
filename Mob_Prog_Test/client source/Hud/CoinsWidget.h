#pragma once
#include <UI/Panel.h>
#include <UI/Label.h>
#include <UI/UiAssetsManager.h>
#include <Core/UserProfile.h>

class CoinsWidget : public Panel
{
public:
	CoinsWidget(const UserProfile& userProfile, UiAssetsManager& assetsManager);
	bool Update(float dTime, const Input& input, bool inputBlocked) override;

private:
	const UserProfile& userProfile;

	void Build(UiAssetsManager& assetsManager);
	Label* label = nullptr;
};