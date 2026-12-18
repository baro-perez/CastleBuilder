#include "Input.h"
#include <cmath>
void Input::BeginFrame()
{
	mouseDelta = { 0, 0 };
	wheel_ = 0;
	clicked_.fill(false);
	keyPressed.fill(false);
}

void Input::HandleEvent(const SDL_Event& e)
{
	switch (e.type)
	{
		case SDL_MOUSEMOTION:
			mousePos = { (float)e.motion.x, (float)e.motion.y };
			mouseDelta.x += (float)e.motion.xrel;
			mouseDelta.y += (float)e.motion.yrel;
			if (down_[SDL_BUTTON_LEFT] && !dragging)
			{
				float dx = mousePos.x - pressPos.x, dy = mousePos.y - pressPos.y;
				if (std::sqrt(dx * dx + dy * dy) > dragThreshold) dragging = true;
			}
			break;
		case SDL_MOUSEBUTTONDOWN:
			if (e.button.button < down_.size()) down_[e.button.button] = true;
			if (e.button.button == SDL_BUTTON_LEFT)
			{
				pressPos = { (float)e.button.x, (float)e.button.y };
				dragging = false;
			}
			break;
		case SDL_MOUSEBUTTONUP:
			if (e.button.button < down_.size())
			{
				down_[e.button.button] = false;
				if (!(e.button.button == SDL_BUTTON_LEFT && dragging))
					clicked_[e.button.button] = true;
			}
			if (e.button.button == SDL_BUTTON_LEFT) dragging = false;
			break;
		case SDL_MOUSEWHEEL:
			wheel_ += e.wheel.y;
			break;
		case SDL_KEYDOWN:
			if (!e.key.repeat) keyPressed[e.key.keysym.scancode] = true;
			break;
	}
}