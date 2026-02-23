#include "StdAfx.h"
#include "BackGround.h"

CBackGround::CBackGround(CWnd* pParantWnd, UINT nBaseBitmapResourceId, UINT nMistBitmapResourceId) :
	m_bIsMist(false),
	m_pParantWnd(pParantWnd)
{
	SetBackGroundImage(nBaseBitmapResourceId,nMistBitmapResourceId);
}

void CBackGround::SetBackGroundImage(UINT nBaseBitmapResourceId, UINT nMistBitmapResourceId)
{
	m_bitmapBase.LoadBitmap(nBaseBitmapResourceId);
	m_bitmapMist.LoadBitmap(nMistBitmapResourceId);
	m_bitmapBase.GetBitmap(&m_bitmapBackGroundInfo);
}

void CBackGround::DrawBackGround()
{
	CClientDC pDC(m_pParantWnd);
	CDC memDC;
	CRect rect;
	::GetClientRect(m_pParantWnd->m_hWnd, &rect);
	memDC.CreateCompatibleDC(&pDC);
	CBitmap *oldbm;
	if(m_bIsMist)
		oldbm = memDC.SelectObject(&m_bitmapMist);
	else
		oldbm = memDC.SelectObject(&m_bitmapBase);

	pDC.BitBlt(rect.left,rect.top,rect.right,rect.bottom,&memDC,0,0,SRCCOPY);

	memDC.SelectObject(oldbm);
	memDC.DeleteDC();
}

void CBackGround::DrawBackGround(CPoint scrollPosition)
{
	CClientDC pDC(m_pParantWnd);
	CDC memDC;
	CRect rect;
	::GetClientRect(m_pParantWnd->m_hWnd, &rect);
	memDC.CreateCompatibleDC(&pDC);
	CBitmap *oldbm;
	if(m_bIsMist)
		oldbm = memDC.SelectObject(&m_bitmapMist);
	else
		oldbm = memDC.SelectObject(&m_bitmapBase);

	pDC.BitBlt(rect.left,rect.top,rect.right,rect.bottom,&memDC,scrollPosition.x,scrollPosition.y,SRCCOPY);

	memDC.SelectObject(oldbm);
	memDC.DeleteDC();
}

void CBackGround::ChangeToBaseCondition()
{
	m_bIsMist=false;
	m_pParantWnd->Invalidate();
}

void CBackGround::ChangeToMistCondition()
{
	m_bIsMist=true;
	m_pParantWnd->Invalidate();
}

int CBackGround::GetWidth()
{
	return m_bitmapBackGroundInfo.bmWidth;
}
int CBackGround::GetHeight()
{
	return m_bitmapBackGroundInfo.bmHeight;
}