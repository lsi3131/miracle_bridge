#include "StdAfx.h"
#include "ControlModeButton.h"


CControlModeButton::CControlModeButton(UINT nAutoBitmapResourceId, UINT nManualBitmapResourceId) :
	CToggleButton(nAutoBitmapResourceId, nManualBitmapResourceId)
{
}

bool CControlModeButton::IsManual()
{
	return m_bIsToggeled;
}

void CControlModeButton::ChangeToAutoCondition()
{
	CToggleButton::ChangeToStandardCondition();
}

void CControlModeButton::ChangeToManualCondition()
{
	CToggleButton::ChangeToToggledCondition();
}