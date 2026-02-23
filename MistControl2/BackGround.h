#pragma once
class CBackGround
{
private:
	CBitmap m_bitmapBase;
	CBitmap m_bitmapMist;
	BITMAP m_bitmapBackGroundInfo;
	CWnd* m_pParantWnd;
	UINT m_bIsMist;
public:
	CBackGround(CWnd* pParantWnd, UINT nBaseBitmapResourceId, UINT nMistBitmapResourceId);
private:
	void SetBackGroundImage(UINT nBaseBitmapResourceId, UINT nMistBitmapResourceId);
public:
	void DrawBackGround();
	void DrawBackGround(CPoint scrollPosition);
	void ChangeToBaseCondition();
	void ChangeToMistCondition();

	int GetWidth();
	int GetHeight(); 
};

