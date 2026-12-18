#include "ControllerModeSwitch.h"

#include <View/MapSelectController.h>
#include <View/GhostController.h>

void ControllerModeSwitch::SwitchMode(Mode m)
{
	mode = m;
	switch (mode)
	{
		default:
			m = Mode::Normal;
		case Mode::Normal:
			ghostController->SetEnabled(false);
			mapSelectController->SetEnabled(true);
			break;
		case Mode::Ghost:
			ghostController->SetEnabled(true);
			mapSelectController->SetEnabled(false);
			break;
		case Mode::Popup:
			ghostController->SetEnabled(false);
			mapSelectController->SetEnabled(false);
			break;
	}
}