#pragma once
#include "IGameController.h"
#include <GameInfrastructure/Renderer.h>
#include <GameInfrastructure/Input.h>
#include <View/Map.h>
#include <View/Buildingview.h>

class MapSelectController : public IGameController
{
public:
	inline MapSelectController(
		const Input& input,
		const Map& map,
		const Camera& camera) :
		input(input),
		map(map),
		camera(camera)
	{}

	virtual void DrawImpl(Renderer& renderer) override;
	virtual void SetEnabled(bool enabled) override;
	void ToggleGrid();

protected:
	virtual void UpdateImpl(float dTime, bool inputBlockedByUI) override;

private:
	const Input& input;

	bool showGridLines = true;
	bool hasGridHover;
	int gridHoverX;
	int gridHoverY;

	const Map& map;
	const Camera& camera;
	BuildingView* hoverBuildingView = nullptr;
};