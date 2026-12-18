#pragma once
#include <SDL.h>
#include <array>
// Our own mouse/keyboard layer. Call BeginFrame() once per frame, then feed
// it every SDL event. Gameplay code only ever talks to this class.
class Input
{
public:
	void BeginFrame();
	void HandleEvent(const SDL_Event& e);

	SDL_FPoint MousePos() const { return mousePos; }
	SDL_FPoint MouseDelta() const { return mouseDelta; }
	bool ButtonDown(Uint8 button) const { return down_[button]; }
	// True on the frame a button was released WITHOUT having been dragged.
	bool Clicked(Uint8 button) const { return clicked_[button]; }
	bool IsDragging() const { return dragging; }
	int  Wheel() const { return wheel_; }
	bool KeyPressed(SDL_Scancode sc) const { return keyPressed[sc]; }

private:
	static constexpr float dragThreshold = 4.0f;  // pixels before a press becomes a drag

	SDL_FPoint mousePos{ 0, 0 }, mouseDelta{ 0, 0 }, pressPos{ 0, 0 };
	std::array<bool, 6> down_{}, clicked_{};
	std::array<bool, SDL_NUM_SCANCODES> keyPressed{};
	bool dragging = false;
	int wheel_ = 0;
};