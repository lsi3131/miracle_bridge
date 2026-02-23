#pragma once
class CConnectImageBox : public CStatic
{
private:
	BITMAP m_bitmapInfoConnect;
	BITMAP m_bitmapInfoDisConnect;
	CBitmap m_bitmapConnect;
	CBitmap m_bitmapDisConnect;
	CWnd* m_pParantWnd;
	bool m_bIsConnect;
public:
	CConnectImageBox(CWnd* pParantWnd, UINT nConnectBitmapResourceId, UINT nDisConnectBitmapResourceId);
	void ChangeToConnect();
	void ChangeToDisConnect();
	void DrawConnectCondition();

	void MoveTo(int x, int y);
	void MoveTo(CPoint pos);

	DECLARE_MESSAGE_MAP()
	afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
};

