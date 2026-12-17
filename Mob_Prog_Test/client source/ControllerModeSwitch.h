#pragma once

#include <View/MapSelectController.h>
#include <View/GhostController.h>

class ControllerModeSwitch
{
public:
	enum Mode { Normal, Ghost, Popup };

	inline ControllerModeSwitch(
		MapSelectController* const mapSelectController,
		GhostController* const ghostController) :
		mode(Mode::Normal),
		mapSelectController(mapSelectController),
		ghostController(ghostController)
	{
		SwitchMode(Mode::Normal);
	}

	inline Mode GetMode() const { return mode; }
	void SwitchMode(Mode m);

private:
	Mode mode;
	MapSelectController* const mapSelectController;
	GhostController* const ghostController;

};