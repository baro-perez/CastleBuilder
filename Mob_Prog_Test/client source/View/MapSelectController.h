#pragma once
#include "IGameController.h"
#include <Core/GameState.h>
#include <GameInfrastructure/Renderer.h>
#include <GameInfrastructure/Input.h>
#include <GameInfrastructure/Camera.h>
#include <View/Grid.h>
#include <Config/MapConfig.h>

class MapSelectController : public IGameController
{
public:
	inline MapSelectController(
		const Input& input,
		const Camera& camera,
		const Grid& grid,
		const MapConfig& mapConfig) :
		input(input),
		camera(camera),
		grid(grid),
		mapConfig(mapConfig)
	{}

	virtual void DrawImpl(Renderer& renderer) override;

protected:
	virtual void UpdateImpl(float dTime, bool inputBlockedByUI) override;

private:
	const Input& input;

	bool showGridLines = true;
	bool hasGridHover;
	int gridHoverX;
	int gridHoverY;

	const Camera& camera;
	const Grid& grid;
	const MapConfig& mapConfig;
};