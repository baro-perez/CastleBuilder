#pragma once
#include "IGameController.h"
#include <GameInfrastructure/Renderer.h>
#include <GameInfrastructure/Input.h>
#include <View/Map.h>
#include <View/Buildingview.h>
#include <ActionList.h>
#include <ControllerModeSwitch.h>
#include <string>

class MapSelectController : public IGameController
{
public:
	inline MapSelectController(
		const Input& input,
		Renderer& renderer,
		const Map& map,
		const Camera& camera,
		Hud& hud,
		GameState& gameState,
		ActionList& lateUpdate,
		ControllerModeSwitch& controllerModeSwitch) :
		input(input),
		renderer(renderer),
		map(map),
		hud(hud),
		gameState(gameState),
		camera(camera),
		lateUpdate(lateUpdate),
		controllerModeSwitch(controllerModeSwitch)
	{}

	virtual void DrawImpl(Renderer& renderer) override;
	virtual void SetEnabled(bool enabled) override;
	void ToggleGrid();

protected:
	virtual void UpdateImpl(float dTime, bool inputBlockedByUI) override;

	void OnBuildingClicked();

private:
	const Input& input;

	bool showGridLines = true;
	bool hasGridHover;
	int gridHoverX;
	int gridHoverY;

	const Map& map;
	const Camera& camera;
	Renderer& renderer;
	Hud& hud;
	GameState& gameState;
	BuildingView* hoverBuildingView = nullptr;
	ActionList& lateUpdate;
	ControllerModeSwitch& controllerModeSwitch;
};