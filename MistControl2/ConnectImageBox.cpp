#include "StdAfx.h"
#include "ConnectImageBox.h"

BEGIN_MESSAGE_MAP(CConnectImageBox, CStatic)
	ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

CConnectImageBox::CConnectImageBox(CWnd* pParantWnd, UINT nConnectBitmapResourceId, UINT nDisConnectBitmapResourceId) : 
	m_pParantWnd(pParantWnd),
	m_bIsConnect(false)
{
	m_bitmapConnect.LoadBitmap(nConnectBitmapResourceId);
	m_bitmapDisConnect.LoadBitmap(nDisConnectBitmapResourceId);
	m_bitmapConnect.GetBitmap(&m_bitmapInfoConnect);
	m_bitmapDisConnect.GetBitmap(&m_bitmapInfoDisConnect);
}

void CConnectImageBox::DrawConnectCondition()
{
	CClientDC pDC(this);
	CDC memDC;
	memDC.CreateCompatibleDC(&pDC);
	CBitmap *oldbm;

	if(m_bIsConnect)
	{
		oldbm = memDC.SelectObject(&m_bitmapConnect);
	}
	else
	{
		oldbm = memDC.SelectObject(&m_bitmapDisConnect);
	}

	pDC.BitBlt(0,0,m_bitmapInfoConnect.bmWidth,  m_bitmapInfoConnect.bmHeight,
		&memDC, 0,0, SRCCOPY);

	memDC.SelectObject(oldbm);
	memDC.DeleteDC();
}


void CConnectImageBox::ChangeToConnect()
{
	m_bIsConnect=true;
	this->Invalidate();
}

void CConnectImageBox::ChangeToDisConnect()
{
	m_bIsConnect=false;
	this->Invalidate();
}


HBRUSH CConnectImageBox::CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/)
{
	DrawConnectCondition();
	return NULL;
}

void CConnectImageBox::MoveTo(int x, int y)
{
	MoveTo(CPoint(x,y));
}

void CConnectImageBox::MoveTo(CPoint pos)
{
	if(m_bIsConnect)
		this->MoveWindow(pos.x, pos.y, m_bitmapInfoConnect.bmWidth, m_bitmapInfoConnect.bmHeight);
	else
		this->MoveWindow(pos.x, pos.y, m_bitmapInfoDisConnect.bmWidth, m_bitmapInfoDisConnect.bmHeight);
}