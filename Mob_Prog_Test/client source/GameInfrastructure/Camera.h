#pragma once
#include <SDL.h>
#include <vector>

// Maps between world space (map pixels) and screen space, with panning
// clamped to the map bounds and three discrete zoom levels.
class Camera
{
public:
	Camera(std::vector<float> zoomFactors);
	void SetWorldSize(float w, float h);
	void SetViewSize(float w, float h);

	void CenterOnWorld(float x, float y);

	// using mouse deltas and current zoom level
	void Pan(float screenDx, float screenDy);

	void ZoomIn();
	void ZoomOut();

	inline SDL_FPoint GetDisplacement() const { return WorldToScreen({ 0.0f, 0.0f }); }
	inline float GetZoomFactor() const { return zoomFactors[zoomIdx]; }
	inline int GetZoomIndex() const { return zoomIdx; }
	void SetZoomIndex(int idx);

	SDL_FPoint WorldToScreen(SDL_FPoint p) const;
	SDL_FPoint ScreenToWorld(SDL_FPoint p) const;

private:
	void Clamp();

	std::vector<float> zoomFactors;
	int zoomIdx = 0;

	// world position of the view's top-left corner
	float x = 0, y = 0;         

	// view size in screen pixels
	float viewW = 1, viewH = 1; 
	float worldW = 1, worldH = 1;
};