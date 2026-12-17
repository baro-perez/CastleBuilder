#include "Camera.h"
#include <algorithm>

Camera::Camera(std::vector<float> zoomFactors) :
	zoomFactors(zoomFactors)
{
}

void Camera::SetWorldSize(float w, float h) { worldW = w; worldH = h; Clamp(); }

void Camera::SetViewSize(float w, float h) { viewW = w; viewH = h; Clamp(); }

void Camera::CenterOnWorld(float x, float y)
{
	auto zoom = GetZoomFactor();
	this->x = x - viewW / (2.0f * zoom);
	this->y = y - viewH / (2.0f * zoom);
	Clamp();
}

void Camera::Pan(float dx, float dy)
{
	x -= dx / GetZoomFactor();
	y -= dy / GetZoomFactor();
	Clamp();
}

void Camera::ZoomIn() { SetZoomIndex(zoomIdx + 1); }
void Camera::ZoomOut() { SetZoomIndex(zoomIdx - 1); }

void Camera::SetZoomIndex(int idx)
{
	idx = std::clamp(idx, 0, (int)zoomFactors.size() - 1);
	if (idx == zoomIdx)
	{
		return;
	}

	// Keep whatever is at the centre of the view at the centre.
	SDL_FPoint centre = ScreenToWorld({ viewW * 0.5f, viewH * 0.5f });
	zoomIdx = idx;
	x = centre.x - viewW / (2.0f * GetZoomFactor());
	y = centre.y - viewH / (2.0f * GetZoomFactor());
	Clamp();
}

SDL_FPoint Camera::WorldToScreen(SDL_FPoint p) const
{
	return { (p.x - x) * GetZoomFactor(), (p.y - y) * GetZoomFactor() };
}

SDL_FPoint Camera::ScreenToWorld(SDL_FPoint p) const
{
	return { p.x / GetZoomFactor() + x, p.y / GetZoomFactor() + y };
}

void Camera::Clamp()
{
	const float visW = viewW / GetZoomFactor();
	const float visH = viewH / GetZoomFactor();
	// If the map is smaller than the view on an axis, centre it; otherwise stay in bounds.
	x = (worldW <= visW) ? (worldW - visW) * 0.5f : std::clamp(x, 0.0f, worldW - visW);
	y = (worldH <= visH) ? (worldH - visH) * 0.5f : std::clamp(y, 0.0f, worldH - visH);
}