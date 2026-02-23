#pragma once
class CToggleButton : public CBitmapButton
{
private:
	BITMAP m_bitmapInfoStandard;
	BITMAP m_bitmapInfoToggled;
	UINT m_nStandardBitmapResourceId;
	UINT m_nToggledBitmapResourceId;
	CWnd* m_pParent;
protected:
	bool m_bIsToggeled;
public:
	//CToggleButton(){}
	CToggleButton(UINT nStandardBitmapResourceId, UINT nToggledBitmapResourceId);
	~CToggleButton(void);
private:
	void SetToggleButtonImage(UINT nStandardBitmapResourceId, UINT nToggledBitmapResourceId);
public:
	void CreateToggleButton(CRect rect, UINT nButtonId);
	void ChangeToStandardCondition();
	void ChangeToToggledCondition();
	void MoveTo(int x, int y);
	void MoveTo(CPoint pos);
public:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnBnClicked();
	afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
};

