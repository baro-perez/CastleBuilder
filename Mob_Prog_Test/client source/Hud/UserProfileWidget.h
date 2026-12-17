#pragma once
#include <UI/Panel.h>
#include <Core/UserProfile.h>
#include <UI/UiAssetsManager.h>
#include <Core/GameState.h>

class UserProfileWidget : public Panel
{
public:
	UserProfileWidget(
		const UserProfile& userProfile,
		const GameState& gameState,
		UiAssetsManager& assetsManager);

private:
	const UserProfile& userProfile;
	const GameState& gameState;

	void Build(UiAssetsManager& assetsManager);
};