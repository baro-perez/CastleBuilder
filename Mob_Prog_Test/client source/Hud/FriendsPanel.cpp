#pragma once
#include "FriendsPanel.h"
#include <UI/Button.h>
#include <Hud/HudConsts.h>
#include <algorithm>

FriendsPanel::FriendsPanel(const UserProfile& userProfile, UiAssetsManager& assetsManager)
	: userProfile(userProfile), assetsManager(assetsManager)
{
	Build();
}

void FriendsPanel::Build()
{
	// Next
	auto* prev = Add<Button>();
	prev->texture = assetsManager.LoadTexture(ImgAssets::ArrowLeft);
	prev->hAlign = HAlign::Left;
	prev->vAlign = VAlign::Center;
	prev->size = { 32, 32 };
	prev->onClick = std::bind(&FriendsPanel::ScrollPrev, this);

	// Previous
	auto* next = Add<Button>();
	next->texture = assetsManager.LoadTexture(ImgAssets::ArrowRight);
	next->hAlign = HAlign::Right;
	next->vAlign = VAlign::Center;
	next->size = { 32, 32 };
	next->onClick = std::bind(&FriendsPanel::ScrollNext, this);

	const int sep = 8;
	panel = Add<Panel>();
	panel->color = { 255, 255, 255, 0 };
	panel->hAlign = HAlign::Left;
	panel->offsetBegin.x = next->size.x + sep;
	panel->offsetEnd.x = prev->size.x + sep;
	panel->expandWidth = true;
	panel->expandHeight = true;

	BuildFriendSlots();
}

bool FriendsPanel::Update(float dTime, const Input& input)
{
	bool result = Panel::Update(dTime, input);

	if (lastPanelWidth != panel->rect.w)
	{
		BuildFriendSlots();
	}
	return result;
}

void FriendsPanel::BuildFriendSlots()
{
	const float slotWidth = FriendSlot::Size;
	const float minSep = 64;

	float panelWidth = panel->rect.w;
	int slots = (int)std::floor(panelWidth / slotWidth);
	float slotsWidth = slots * slotWidth;

	// Account for the minimum separation, if not enough, reduce number of slots
	auto extraRoom = panelWidth - (slotsWidth + (slots - 1) * minSep);
	while (extraRoom < 0)
	{
		slots--;
		slotsWidth -= slotWidth;
		extraRoom = panelWidth - (slotsWidth + (slots - 1) * minSep);
	}

	// We're going to spread evenly
	float sep = (panelWidth - slotsWidth) / (slots + 1);

	// Remove excess slots
	if (slotWidgets.size() > slots)
	{
		slotWidgets.erase(slotWidgets.begin() + slots, slotWidgets.end());
	}

	auto friends = userProfile.GetFriends();

	// Set existing slots
	int i;
	for (i = 0; i < slotWidgets.size(); ++i)
	{
		auto friendData = GetFriend(friends, i + scrollPage * slots);
		SetFriendSlot(slotWidgets[i], friendData, i, slotsWidth, sep);
	}

	// Create new slots
	for (; i < slots; ++i)
	{
		auto friendData = GetFriend(friends, i + scrollPage * slots);
		auto slot = panel->Add<FriendSlot>(assetsManager);
		slotWidgets.push_back(slot);
		SetFriendSlot(slot, friendData, i, slotWidth, sep);
	}

	lastPanelWidth = panelWidth;
}

const FriendData* FriendsPanel::GetFriend(
	const std::vector<FriendData>& friends,
	int friendIndex)
{
	return friendIndex < friends.size() ?
		&friends[friendIndex] : nullptr;
}

void FriendsPanel::SetFriendSlot(
	FriendSlot* slot,
	const FriendData* friendData,
	int i, float slotsWidth, float sep)
{
	slot->offsetBegin.x = sep + (sep + slotsWidth) * i;
	slot->hAlign = HAlign::Left;
	slot->vAlign = VAlign::Top;
	slot->size.x = slotsWidth;
	slot->expandHeight = true;
	slot->Set(friendData);
	//slot->color = i & 1 ?
	//	SDL_Color{ 255, 128, 0, 255 } :
	//	SDL_Color{ 255, 255, 0, 255 };
}

void FriendsPanel::Scroll(bool fwd)
{
	auto friends = userProfile.GetFriends();

	scrollPage = std::clamp(scrollPage + (fwd ? 1 : -1),
		0, (int)std::ceil(friends.size() / slotWidgets.size()));

	for (int i = 0; i < slotWidgets.size(); ++i)
	{
		auto friendData = GetFriend(friends, i + scrollPage * slotWidgets.size());
		slotWidgets[i]->Set(friendData);
	}
}
