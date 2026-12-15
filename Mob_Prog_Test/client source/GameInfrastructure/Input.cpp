#include "Input.h"
#include <cmath>
void Input::BeginFrame()
{
	mouseDelta_ = { 0, 0 };
	wheel_ = 0;
	clicked_.fill(false);
	keyPressed_.fill(false);
}

void Input::HandleEvent(const SDL_Event& e)
{
	switch (e.type)
	{
		case SDL_MOUSEMOTION:
			mousePos_ = { (float)e.motion.x, (float)e.motion.y };
			mouseDelta_.x += (float)e.motion.xrel;
			mouseDelta_.y += (float)e.motion.yrel;
			if (down_[SDL_BUTTON_LEFT] && !dragging_)
			{
				float dx = mousePos_.x - pressPos_.x, dy = mousePos_.y - pressPos_.y;
				if (std::sqrt(dx * dx + dy * dy) > kDragThreshold) dragging_ = true;
			}
			break;
		case SDL_MOUSEBUTTONDOWN:
			if (e.button.button < down_.size()) down_[e.button.button] = true;
			if (e.button.button == SDL_BUTTON_LEFT)
			{
				pressPos_ = { (float)e.button.x, (float)e.button.y };
				dragging_ = false;
			}
			break;
		case SDL_MOUSEBUTTONUP:
			if (e.button.button < down_.size())
			{
				down_[e.button.button] = false;
				if (!(e.button.button == SDL_BUTTON_LEFT && dragging_))
					clicked_[e.button.button] = true;
			}
			if (e.button.button == SDL_BUTTON_LEFT) dragging_ = false;
			break;
		case SDL_MOUSEWHEEL:
			wheel_ += e.wheel.y;
			break;
		case SDL_KEYDOWN:
			if (!e.key.repeat) keyPressed_[e.key.keysym.scancode] = true;
			break;
	}
}