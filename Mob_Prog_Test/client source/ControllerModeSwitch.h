#pragma once

class MapSelectController;
class GhostController;

class ControllerModeSwitch
{
public:
	enum Mode { Normal, Ghost, Popup };

	inline void Init(
		MapSelectController* mapSelectCtrl,
		GhostController* ghostCtrl)
	{
		mapSelectController = mapSelectCtrl;
		ghostController = ghostCtrl;
		SwitchMode(Mode::Normal);
	}

	inline Mode GetMode() const { return mode; }
	void SwitchMode(Mode m);

private:
	Mode mode;
	MapSelectController* mapSelectController;
	GhostController* ghostController;

};