#pragma once
#include <vector>
#include <UI/Panel.h>
#include <UI/UiAssetsManager.h>
#include <Core/UserProfile.h>
#include "FriendSlot.h"

class FriendsPanel : public Panel
{
public:
	FriendsPanel(const UserProfile& userProfile, UiAssetsManager& assetsManager);
	bool Update(float dTime, const Input& input, bool inputBlocked) override;

private:
	const UserProfile& userProfile;
	UiAssetsManager& assetsManager;

	void Build();
	void BuildFriendSlots();

	const FriendData* GetFriend(const std::vector<FriendData>& friends, int friendIndex);

	void SetFriendSlot(FriendSlot* slot, const FriendData* friendData,
		int displayIndex, float slotsWidth, float separationn);

	Panel* panel = nullptr;
	float lastPanelWidth = 0;
	int scrollPage = 0;
	std::vector<FriendSlot*> slotWidgets = {};

	inline void ScrollPrev() { Scroll(false);  }
	inline void ScrollNext() { Scroll(true); }
	void Scroll(bool forward);
};