#pragma once
class CSetupButton : public  CBitmapButton
{
public:
	enum ButtonCondition
	{
		SETUP,
		TRANSMIT,
		ERROR_TO_TRANSMIT
	};
private:
	BITMAP m_bitmapInfoSetup;
	BITMAP m_bitmapInfoTransmit;
	BITMAP m_bitmapInfoError;
	UINT m_nSetupBitmapResourceId;
	UINT m_nTransmitBitmapResourceId;
	UINT m_nErrorBitmapResourceId;
	ButtonCondition m_curButtonCondition;
	CWnd* m_pParent;
public:
	CSetupButton(UINT nSetupBitmapResourceId, UINT nTransmitBitmapResourceId, UINT nErrorBitmapResourceId);
	void ChangeToSetupCondition();
	void ChangeToTransmitCondition();
	void ChangeToErrorCondition();
	bool IsSetupCondition();
	bool IsTransmitCondition();
	bool IsErrorCondition();

	void MoveTo(int x, int y);
	void MoveTo(CPoint pos);
	DECLARE_MESSAGE_MAP()
	afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
};

