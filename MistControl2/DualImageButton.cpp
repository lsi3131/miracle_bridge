#include "StdAfx.h"
#include "DualImageButton.h"
#include "resource.h"

BEGIN_MESSAGE_MAP(CDualImageButton, CBitmapButton)
	ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

CDualImageButton::CDualImageButton( UINT nStandardBitmapResourceId, UINT nToggledBitmapResourceId) :
	m_bAlter(FALSE)
{
	SetToggleButtonImage(nStandardBitmapResourceId, nToggledBitmapResourceId);
}

CDualImageButton::~CDualImageButton(void)
{
}

void CDualImageButton::SetToggleButtonImage(UINT nStandardBitmapResourceId, UINT nToggledBitmapResourceId)
{
	m_nStandardBitmapResourceId = nStandardBitmapResourceId;
	m_nToggledBitmapResourceId = nToggledBitmapResourceId;

	CBitmap bitmapStandartd;
	bitmapStandartd.LoadBitmap(m_nStandardBitmapResourceId);
	bitmapStandartd.GetBitmap(&m_bitmapInfoStandard);

	CBitmap bitmapToggled;
	bitmapToggled.LoadBitmap(m_nToggledBitmapResourceId);
	bitmapStandartd.GetBitmap(&m_bitmapInfoToggled);
}

void CDualImageButton::ChangeToStandardCondition()
{
	m_bAlter=false;
	this->Invalidate();
}

void CDualImageButton::ChangeToAlterCondition()
{
	m_bAlter=true;
	this->Invalidate();
}

HBRUSH CDualImageButton::CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/)
{
	if(m_bAlter)
	{
		this->LoadBitmaps(m_nToggledBitmapResourceId);
		SizeToContent();
	}
	else
	{
		this->LoadBitmaps(m_nStandardBitmapResourceId);
		SizeToContent();
	}

	return NULL;
}

void CDualImageButton::MoveTo(int x, int y)
{
	MoveTo(CPoint(x,y));
}

void CDualImageButton::MoveTo(CPoint pos)
{
	if(m_bAlter)
		this->MoveWindow(pos.x, pos.y, m_bitmapInfoToggled.bmWidth, m_bitmapInfoToggled.bmHeight);
	else
		this->MoveWindow(pos.x, pos.y, m_bitmapInfoStandard.bmWidth, m_bitmapInfoStandard.bmHeight);
}
