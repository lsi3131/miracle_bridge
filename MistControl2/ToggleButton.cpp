#include "StdAfx.h"
#include "ToggleButton.h"
#include "resource.h"

BEGIN_MESSAGE_MAP(CToggleButton, CBitmapButton)
	ON_CONTROL_REFLECT(BN_CLICKED, &CToggleButton::OnBnClicked)
	ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

CToggleButton::CToggleButton( UINT nStandardBitmapResourceId, UINT nToggledBitmapResourceId) :
	m_bIsToggeled(false)
{
	SetToggleButtonImage(nStandardBitmapResourceId, nToggledBitmapResourceId);
}

CToggleButton::~CToggleButton(void)
{
	//생성자에서 SizeToContent를 사용하면 에러가 발생.. 왜?
}

void CToggleButton::SetToggleButtonImage(UINT nStandardBitmapResourceId, UINT nToggledBitmapResourceId)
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

void CToggleButton::CreateToggleButton(CRect rect, UINT nButtonId)
{
	this->Create(NULL, WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, rect, m_pParent, nButtonId);
}

void CToggleButton::ChangeToStandardCondition()
{
	m_bIsToggeled=false;
	this->Invalidate();
}

void CToggleButton::ChangeToToggledCondition()
{
	m_bIsToggeled=true;
	this->Invalidate();
}

void CToggleButton::OnBnClicked()
{
	if(m_bIsToggeled)
		ChangeToStandardCondition();
	else
		ChangeToToggledCondition();
}

HBRUSH CToggleButton::CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/)
{
	// TODO:  여기서 DC의 특성을 변경합니다.
	if(m_bIsToggeled)
	{
		this->LoadBitmaps(m_nToggledBitmapResourceId);
		SizeToContent();
	}
	else
	{
		this->LoadBitmaps(m_nStandardBitmapResourceId);
		SizeToContent();
	}
	// TODO:  부모 처리기가 호출되지 않을 경우 Null이 아닌 브러시를 반환합니다.
	return NULL;
}

void CToggleButton::MoveTo(int x, int y)
{
	MoveTo(CPoint(x,y));
}

void CToggleButton::MoveTo(CPoint pos)
{
	if(m_bIsToggeled)
		this->MoveWindow(pos.x, pos.y, m_bitmapInfoToggled.bmWidth, m_bitmapInfoToggled.bmHeight);
	else
		this->MoveWindow(pos.x, pos.y, m_bitmapInfoStandard.bmWidth, m_bitmapInfoStandard.bmHeight);
}
