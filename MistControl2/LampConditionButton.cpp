#include "StdAfx.h"
#include "LampConditionButton.h"

CLampConditionButton::CLampConditionButton(UINT nLampOffBitmapResourceId, UINT nLampOnBitmapResourceId) :
	CToggleButton(nLampOffBitmapResourceId, nLampOnBitmapResourceId)
{
}

bool CLampConditionButton::IsLampOn()
{
	return m_bIsToggeled;
}

void CLampConditionButton::ChangeToLampOffCondition()
{
	CToggleButton::ChangeToStandardCondition();
}

void CLampConditionButton::ChangeToLampOnCondition()
{
	CToggleButton::ChangeToToggledCondition();
}
