#pragma once
#include <UI/Panel.h>
#include <UI/ProgressBar.h>
#include <UI/UIAssetsManager.h>
#include <Core/UserProfile.h>

class HapinessMeter : public Panel
{
public:
	HapinessMeter(const UserProfile& userProfile, UiAssetsManager& assetsManager);
	bool Update(float dTime, const Input& input, bool inputBlocked) override;

private:
	const UserProfile& userProfile;

	ProgressBar* progressBar = nullptr;

	void Build(UiAssetsManager& assetsManager);

};