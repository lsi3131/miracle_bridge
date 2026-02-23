#pragma once
#include "ToggleButton.h"

class CLampConditionButton : public CToggleButton
{
public:
	CLampConditionButton(UINT nLampOffBitmapResourceId, UINT nLampOnBitmapResourceId);
	bool IsLampOn();
	void ChangeToLampOffCondition();
	void ChangeToLampOnCondition();
};

