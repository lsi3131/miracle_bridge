#pragma once
#include "stdafx.h"

class CDualImageButton : public CBitmapButton
{
private:
	BITMAP m_bitmapInfoStandard;
	BITMAP m_bitmapInfoToggled;
	UINT m_nStandardBitmapResourceId;
	UINT m_nToggledBitmapResourceId;
	CWnd* m_pParent;
	BOOL m_bAlter;
public:
	CDualImageButton(UINT nStandardBitmapResourceId, UINT nToggledBitmapResourceId);
	~CDualImageButton(void);
private:
	void SetToggleButtonImage(UINT nStandardBitmapResourceId, UINT nToggledBitmapResourceId);
public:
	void ChangeToStandardCondition();
	void ChangeToAlterCondition();
	void MoveTo(int x, int y);
	void MoveTo(CPoint pos);
public:
	DECLARE_MESSAGE_MAP()
	afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
};