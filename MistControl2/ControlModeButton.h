#pragma once
#include "ToggleButton.h"
class CControlModeButton : public CToggleButton
{
public:
	CControlModeButton(UINT nAutoBitmapResourceId, UINT nManualBitmapResourceId);
	bool IsManual();
	void ChangeToAutoCondition();
	void ChangeToManualCondition();
};

