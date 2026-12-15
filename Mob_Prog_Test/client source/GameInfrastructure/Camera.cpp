#include "Camera.h"
#include <algorithm>

void Camera::SetWorldSize(float w, float h) { worldW_ = w; worldH_ = h; Clamp(); }

void Camera::SetViewSize(float w, float h) { viewW_ = w; viewH_ = h; Clamp(); }

void Camera::Pan(float dx, float dy)
{
	x_ -= dx / Zoom();
	y_ -= dy / Zoom();
	Clamp();
}

void Camera::ZoomIn() { SetZoomIndex(zoomIdx_ + 1); }
void Camera::ZoomOut() { SetZoomIndex(zoomIdx_ - 1); }

void Camera::SetZoomIndex(int idx)
{
	idx = std::clamp(idx, 0, 2);
	if (idx == zoomIdx_) return;
	// Keep whatever is at the centre of the view at the centre.
	SDL_FPoint centre = ScreenToWorld({ viewW_ * 0.5f, viewH_ * 0.5f });
	zoomIdx_ = idx;
	x_ = centre.x - viewW_ / (2.0f * Zoom());
	y_ = centre.y - viewH_ / (2.0f * Zoom());
	Clamp();
}

SDL_FPoint Camera::WorldToScreen(SDL_FPoint p) const
{
	return { (p.x - x_) * Zoom(), (p.y - y_) * Zoom() };
}

SDL_FPoint Camera::ScreenToWorld(SDL_FPoint p) const
{
	return { p.x / Zoom() + x_, p.y / Zoom() + y_ };
}

void Camera::Clamp()
{
	const float visW = viewW_ / Zoom();
	const float visH = viewH_ / Zoom();
	// If the map is smaller than the view on an axis, centre it; otherwise stay in bounds.
	x_ = (worldW_ <= visW) ? (worldW_ - visW) * 0.5f : std::clamp(x_, 0.0f, worldW_ - visW);
	y_ = (worldH_ <= visH) ? (worldH_ - visH) * 0.5f : std::clamp(y_, 0.0f, worldH_ - visH);
}