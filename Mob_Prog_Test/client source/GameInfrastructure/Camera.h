#pragma once
#include <SDL.h>

// Maps between world space (map pixels) and screen space, with panning
// clamped to the map bounds and three discrete zoom levels.
class Camera
{
public:
	void SetWorldSize(float w, float h);
	void SetViewSize(float w, float h);

	void Pan(float screenDx, float screenDy);   // drag: content follows the mouse
	void ZoomIn();
	void ZoomOut();

	float Zoom() const { return kZoomLevels[zoomIdx_]; }
	SDL_FPoint WorldToScreen(SDL_FPoint p) const;
	SDL_FPoint ScreenToWorld(SDL_FPoint p) const;

private:
	void SetZoomIndex(int idx);
	void Clamp();

	static constexpr float kZoomLevels[3] = { 0.5f, 1.0f, 1.5f };
	int zoomIdx_ = 1;
	float x_ = 0, y_ = 0;          // world position of the view's top-left corner
	float viewW_ = 1, viewH_ = 1;  // view size in screen pixels
	float worldW_ = 1, worldH_ = 1;
};