#include "StdAfx.h"
#include "SetupButton.h"

BEGIN_MESSAGE_MAP(CSetupButton, CBitmapButton)
	ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

CSetupButton::CSetupButton(UINT nSetupBitmapResourceId, UINT nTransmitBitmapResourceId, UINT nErrorBitmapResourceId) :
m_nSetupBitmapResourceId(nSetupBitmapResourceId),
	m_nTransmitBitmapResourceId(nTransmitBitmapResourceId),
	m_nErrorBitmapResourceId(nErrorBitmapResourceId),
	m_curButtonCondition(SETUP)
{
	CBitmap bitmapSetup;
	bitmapSetup.LoadBitmap(m_nSetupBitmapResourceId);
	bitmapSetup.GetBitmap(&m_bitmapInfoSetup);

	CBitmap bitmapTransmit;
	bitmapTransmit.LoadBitmap(m_nTransmitBitmapResourceId);
	bitmapTransmit.GetBitmap(&m_bitmapInfoTransmit);

	CBitmap bitmapError;
	bitmapError.LoadBitmap(m_nErrorBitmapResourceId);
	bitmapError.GetBitmap(&m_bitmapInfoError);
}

void CSetupButton::ChangeToSetupCondition()
{
	m_curButtonCondition=SETUP;
	this->Invalidate();
}

void CSetupButton::ChangeToTransmitCondition()
{
	m_curButtonCondition=TRANSMIT;
	this->Invalidate();
}

void CSetupButton::ChangeToErrorCondition()
{
	m_curButtonCondition=ERROR_TO_TRANSMIT;
	this->Invalidate();
}

bool CSetupButton::IsSetupCondition()
{
	return m_curButtonCondition==SETUP ?  true : false;
}
bool CSetupButton::IsTransmitCondition()
{
	return m_curButtonCondition==TRANSMIT ? true : false;
}

bool CSetupButton::IsErrorCondition()
{
	return m_curButtonCondition==ERROR_TO_TRANSMIT ? true : false;
}

HBRUSH CSetupButton::CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/)
{
	// TODO:  여기서 DC의 특성을 변경합니다.
	switch(m_curButtonCondition)
	{
	case SETUP:
		this->LoadBitmaps(m_nSetupBitmapResourceId);
		SizeToContent();
		break;
	case TRANSMIT:
		this->LoadBitmaps(m_nTransmitBitmapResourceId);
		SizeToContent();
		break;
	case ERROR_TO_TRANSMIT:
		this->LoadBitmaps(m_nErrorBitmapResourceId);
		SizeToContent();
		break;
	}

	// TODO:  부모 처리기가 호출되지 않을 경우 Null이 아닌 브러시를 반환합니다.
	return NULL;
}

void CSetupButton::MoveTo(int x, int y)
{
	MoveTo(CPoint(x,y));
}

void CSetupButton::MoveTo(CPoint pos)
{
	switch(m_curButtonCondition)
	{
	case SETUP:
		this->MoveWindow(pos.x, pos.y, m_bitmapInfoSetup.bmWidth, m_bitmapInfoSetup.bmHeight);
		break;
	case TRANSMIT:
		this->MoveWindow(pos.x, pos.y, m_bitmapInfoTransmit.bmWidth, m_bitmapInfoTransmit.bmHeight);
		break;
	case ERROR_TO_TRANSMIT:
		this->MoveWindow(pos.x, pos.y, m_bitmapInfoError.bmWidth, m_bitmapInfoError.bmHeight);
		break;
	}
}

