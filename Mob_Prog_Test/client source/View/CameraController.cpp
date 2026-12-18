#include "CameraController.h"

CameraController::CameraController(
	Renderer& renderer, 
	const Input& input, 
	Camera& camera,
	const MapConfig& cfg) :
	renderer(renderer),
	input(input),
	camera(camera)
{
	camera.SetWorldSize((float)cfg.width, (float)cfg.height);

	auto viewSize = renderer.OutputSize();
	camera.SetViewSize((float)viewSize.x, (float)viewSize.y);
	camera.SetZoomIndex(cfg.camera.initialZoomLevel);

	// Center camera
	camera.CenterOnWorld(
		cfg.width * 0.5f + cfg.grid.offsetX,
		cfg.height * 0.5f + cfg.grid.offsetY);
}

void CameraController::UpdateImpl(float dTime, bool inputBlockedByUi)
{
	SDL_Point viewSize = renderer.OutputSize();
	camera.SetViewSize((float)viewSize.x, (float)viewSize.y);

	if (inputBlockedByUi)
	{
		return;
	}

	// Pan: left-drag. A press that never moves past the drag threshold stays a
	// click, which later will be used for placing/selecting buildings.
	if (input.IsDragging() && input.ButtonDown(SDL_BUTTON_LEFT))
	{
		SDL_FPoint d = input.MouseDelta();
		camera.Pan(d.x, d.y);
	}

	// Zoom: mouse wheel or +/- keys.
	if (input.Wheel() > 0 || input.KeyPressed(SDL_SCANCODE_EQUALS) || input.KeyPressed(SDL_SCANCODE_KP_PLUS))
	{
		camera.ZoomIn();
	}

	if (input.Wheel() < 0 || input.KeyPressed(SDL_SCANCODE_MINUS) || input.KeyPressed(SDL_SCANCODE_KP_MINUS))
	{
		camera.ZoomOut();
	}
}