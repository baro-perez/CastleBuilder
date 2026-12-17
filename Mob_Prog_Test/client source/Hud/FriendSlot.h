#pragma once
#include <UI/Panel.h>
#include <UI/Label.h>
#include <UI/Image.h>
#include <UI/UiAssetsManager.h>
#include <Core/FriendData.h>

class FriendSlot : public Panel
{
public:
	FriendSlot(UiAssetsManager& assetsManager);

	void Set(const FriendData* friendData);

	inline static const float Size = 92;

private:
	UiAssetsManager& assetsManager;
	const FriendData* friendData;

	Image* avatar = nullptr;
	Label* label = nullptr;

	void Build();
};