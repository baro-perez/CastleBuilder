#pragma once
#include <UI/Panel.h>
#include <UI/Label.h>
#include <UI/Button.h>
#include <UI/UiAssetsManager.h>
#include <Core/FriendData.h>

class FriendSlot : public Panel
{
public:
	FriendSlot(UiAssetsManager& assetsManager);

	void Set(const FriendData* friendData);

	inline static const float Size = 64;

private:
	UiAssetsManager& assetsManager;
	const FriendData* friendData;

	Button* avatar = nullptr;
	Label* nameLabel = nullptr;
	Label* levelLabel = nullptr;

	void Build();
};