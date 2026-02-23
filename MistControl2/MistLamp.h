#pragma once

class CMistLamp : public CStatic
{
public:
	enum{
		ID_TIMER_LAMP_FLICKER
	};
	
private:
	static int m_nLampId;
	bool m_bIsLampOn;
	CBitmap m_bitmapLampOn;
	CBitmap m_bitmapLampOff;
	BITMAP m_bitmapInfoLampOn;
	BITMAP m_bitmapInfoLampOff;
	CWnd* m_pParantWnd;
	CPoint m_pos;
	CDC m_dcLamp;
public:
	CMistLamp(CWnd* pParantWnd, UINT nLampOnBitmapResourceId, UINT nLampOffBitmapResourceId);
	void CreateMistLamp(int xPos, int yPos);
	void DrawLamp();

	void StartFlickerLamp();
	void StopFlickerLamp();
	
	void ChangeToLampOnCondition();
	void ChangeToLampOffCondition();
	
	DECLARE_MESSAGE_MAP()
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
};

