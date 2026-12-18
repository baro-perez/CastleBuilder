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
	auto* label = Add<Label>(
		assetsManager.GetRenderer(),
		assetsManager.LoadFont(FontAssets::Roboto, FontAssets::MediumSize),
		"Friends");
	label->shadow = true;
	label->color = UiColors::HudText;
	label->hAlign = HAlign::Left;
	label->vAlign = VAlign::Top;
	label->offsetBegin = { 8, 8 };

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

bool FriendsPanel::Update(float dTime, const Input& input, bool inputBlocked)
{
	bool result = Panel::Update(dTime, input, inputBlocked);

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

	auto friends = userProfile.GetFriends();

	// Account for the minimum separation, if not enough, reduce number of slots
	auto extraRoom = panelWidth - (slotsWidth + (slots - 1) * minSep);
	while (extraRoom < 0)
	{
		slots--;
		slotsWidth -= slotWidth;
		extraRoom = panelWidth - (slotsWidth + (slots - 1) * minSep);
	}

	scrollPage = slots <= 0 || friends.size() <= 0 ? 0 :
		std::clamp(scrollPage, 0, (int)std::ceil(friends.size() / (float)slots) - 1);

	// We're going to spread evenly
	float sep = (panelWidth - slotsWidth) / (slots + 1);

	// Remove excess slots
	int i;
	for (i = slots; i < slotWidgets.size(); ++i)
	{
		SetFriendSlot(slotWidgets[i], nullptr, i, slotWidth, sep);
	}

	// Set existing slots
	for (i = 0; i < slots && i < slotWidgets.size(); ++i)
	{
		auto friendData = GetFriend(friends, i + scrollPage * slots);
		SetFriendSlot(slotWidgets[i], friendData, i, slotWidth, sep);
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
	int i, float slotWidth, float sep)
{
	slot->offsetBegin.x = sep + (sep + slotWidth) * i;
	slot->hAlign = HAlign::Left;
	slot->vAlign = VAlign::Top;
	slot->size.x = slotWidth;
	slot->expandHeight = true;
	slot->Set(friendData);
	//slot->color = i & 1 ?
	//	SDL_Color{ 255, 128, 0, 255 } :
	//	SDL_Color{ 255, 255, 0, 255 };
}

void FriendsPanel::Scroll(bool fwd)
{
	auto friends = userProfile.GetFriends();

	scrollPage = slotWidgets.size() <= 0 || friends.size() <= 0 ? 0 :
		std::clamp(scrollPage + (fwd ? 1 : -1),
		0, (int)std::ceil(friends.size() / (float)slotWidgets.size()) - 1);

	for (int i = 0; i < slotWidgets.size(); ++i)
	{
		auto friendData = GetFriend(friends, i + scrollPage * (int)slotWidgets.size());
		slotWidgets[i]->Set(friendData);
	}
}
