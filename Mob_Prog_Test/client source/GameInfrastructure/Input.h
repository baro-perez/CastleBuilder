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

	SDL_FPoint MousePos() const { return mousePos_; }
	SDL_FPoint MouseDelta() const { return mouseDelta_; }
	bool ButtonDown(Uint8 button) const { return down_[button]; }
	// True on the frame a button was released WITHOUT having been dragged.
	bool Clicked(Uint8 button) const { return clicked_[button]; }
	bool IsDragging() const { return dragging_; }
	int  Wheel() const { return wheel_; }
	bool KeyPressed(SDL_Scancode sc) const { return keyPressed_[sc]; }

private:
	static constexpr float kDragThreshold = 4.0f;  // pixels before a press becomes a drag

	SDL_FPoint mousePos_{ 0, 0 }, mouseDelta_{ 0, 0 }, pressPos_{ 0, 0 };
	std::array<bool, 6> down_{}, clicked_{};
	std::array<bool, SDL_NUM_SCANCODES> keyPressed_{};
	bool dragging_ = false;
	int wheel_ = 0;
};