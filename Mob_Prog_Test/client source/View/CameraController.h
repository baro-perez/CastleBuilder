#pragma once
#include "IGameController.h"
#include <Core/GameState.h>
#include <Config/MapConfig.h>
#include <GameInfrastructure/Camera.h>
#include <GameInfrastructure/Input.h>

class CameraController : public IGameController
{
public:
	CameraController(
		Renderer& renderer,
		const Input& input,
		Camera& camera,
		const MapConfig& cfg);

protected:
	virtual void UpdateImpl(float dTime, bool inputBlockedByUI) override;

private:
	Renderer& renderer;
	Camera& camera;
	const Input& input;
};