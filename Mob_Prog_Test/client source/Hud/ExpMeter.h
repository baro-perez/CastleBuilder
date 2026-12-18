#pragma once
#include <UI/Panel.h>
#include <UI/UiAssetsManager.h>
#include <Core/UserProfile.h>
#include <UI/ProgressBar.h>

class ExpMeter : public Panel
{
public:
	ExpMeter(const UserProfile& userProfile, UiAssetsManager& assetsManager);
	bool Update(float dTime, const Input& input, bool inputBlocked) override;

private:
	const UserProfile& userProfile;

	void Build(UiAssetsManager& assetsManager);

	ProgressBar* progressBar = nullptr;
};