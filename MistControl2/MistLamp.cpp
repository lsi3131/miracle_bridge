#include "StdAfx.h"
#include "MistLamp.h"

int CMistLamp::m_nLampId = 60000;

BEGIN_MESSAGE_MAP(CMistLamp, CStatic)
	ON_WM_TIMER()
	ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

CMistLamp::CMistLamp(CWnd* pParantWnd, UINT nLampOnBitmapResourceId, UINT nLampOffBitmapResourceId) :
	m_pParantWnd(pParantWnd),
	m_bIsLampOn(false)
{
	m_bitmapLampOn.LoadBitmap(nLampOnBitmapResourceId);
	m_bitmapLampOff.LoadBitmap(nLampOffBitmapResourceId);
	m_bitmapLampOn.GetBitmap(&m_bitmapInfoLampOn);
	m_bitmapLampOff.GetBitmap(&m_bitmapInfoLampOff);
}

void CMistLamp::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if(m_bIsLampOn)
		ChangeToLampOffCondition();
	else
		ChangeToLampOnCondition();

	CStatic::OnTimer(nIDEvent);
}

void CMistLamp::DrawLamp()
{
	CClientDC pDC(this);
	CDC memDC;
	memDC.CreateCompatibleDC(&pDC);
	CBitmap *oldbm;

	if(m_bIsLampOn)
	{
		oldbm = memDC.SelectObject(&m_bitmapLampOn);
	}
	else
	{
		oldbm = memDC.SelectObject(&m_bitmapLampOff);
	}

	pDC.TransparentBlt(0, 0, m_bitmapInfoLampOn.bmWidth, m_bitmapInfoLampOn.bmHeight, 
		&memDC,0, 0, m_bitmapInfoLampOn.bmWidth, m_bitmapInfoLampOn.bmHeight, RGB(200,0,200));
	
	memDC.SelectObject(oldbm);
	memDC.DeleteDC();
}

void CMistLamp::StartFlickerLamp()
{
	this->SetTimer(ID_TIMER_LAMP_FLICKER,1000,NULL);
}

void CMistLamp::StopFlickerLamp()
{
	this->KillTimer(ID_TIMER_LAMP_FLICKER);
}

void CMistLamp::ChangeToLampOnCondition()
{
	m_bIsLampOn=true;
	this->Invalidate();
}

void CMistLamp::ChangeToLampOffCondition()
{
	m_bIsLampOn=false;
	this->Invalidate();
}

void CMistLamp::CreateMistLamp(int xPos, int yPos)
{
	m_pos.x = xPos;
	m_pos.y = yPos;
	this->Create(NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP,
		CRect(m_pos.x, m_pos.y ,m_pos.x + m_bitmapInfoLampOff.bmWidth, m_pos.y + m_bitmapInfoLampOff.bmHeight), m_pParantWnd);
}

HBRUSH CMistLamp::CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/)
{
	DrawLamp();
	return NULL;
}
