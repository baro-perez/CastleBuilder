#pragma once
#include <string>
#include <Utils.h>

namespace ImgAssets
{
	const std::string ZoomIn = "zoomin.png";
	const std::string ZoomOut = "zoomout.png";
	const std::string Grid = "grid.png";
	const std::string ArrowLeft = "previous.png";
	const std::string ArrowRight = "next.png";
	const std::string Shop = "shop.png";
	const std::string Coin = "coin.png";
	const std::string Happiness = "Smiley.png";
	const std::string Avatar = "profile.png";
	const std::string Close = "close.png";
}

namespace FontAssets
{
	const std::string Roboto = "Roboto_SemiCondensed-Medium.ttf";
	const int TinySize = 10;
	const int SmallSize = 14;
	const int MediumSize = 18;
	const int LargeSize = 40;
}

namespace UiColors
{
	const SDL_Color BottomPanelColor = Utils::Hex2SdlColor("#ffa800");

	const SDL_Color HudText = Utils::Hex2SdlColor("#F0F0D0");
	const SDL_Color ProgressBarBg = Utils::Hex2SdlColor("#ababa9");

	const SDL_Color ExpColor = Utils::Hex2SdlColor("#00e4fd");

	const SDL_Color HappyColor = Utils::Hex2SdlColor("#3bfd00");
	const SDL_Color SatisfiedColor = Utils::Hex2SdlColor("#fde500");
	const SDL_Color UnsatisfiedColor = Utils::Hex2SdlColor("#fd8b00");
	const SDL_Color UnhappyColor = Utils::Hex2SdlColor("#fd4c00");

	const float WindowBorderThick = 2;
	const SDL_Color WindowBorder = Utils::Hex2SdlColor("#202010");
	const SDL_Color WindowFill = Utils::Hex2SdlColor("#F0F0E7");
	const SDL_Color WindowTitleFill = Utils::Hex2SdlColor("#ffa800");
	const SDL_Color WindowTitle = Utils::Hex2SdlColor("#F0F0D0");

	const SDL_Color WindowText = Utils::Hex2SdlColor("#202010");
}