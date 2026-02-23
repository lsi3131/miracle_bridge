#include "StdAfx.h"
#include "MistLampArray.h"

CMistLampArray::CMistLampArray(CWnd* pParantWnd, UINT nLampOnBitmapResourceId, UINT nLampOffBitmapResourceId, 
	int nIntervalOfLamp, int nNumOfLamp) :
	m_pParantWnd(pParantWnd),
	m_nLampOnBitmapResourceId(nLampOnBitmapResourceId),
	m_nLampOffBitmapResourceId(nLampOffBitmapResourceId),
	m_nNumOfLamp(nNumOfLamp),
	m_nIntervalOfLamp(nIntervalOfLamp)
{
}

CMistLampArray::~CMistLampArray()
{
	for(int i=0; i< m_nNumOfLamp; i++)
	{
		delete m_arrayMistLamp[i];
	}
}

void CMistLampArray::CreateLampArray(CPoint pos, int nIntervalOfLamp, int nNumOfLamp)
{
	m_nNumOfLamp = nNumOfLamp;
	CreateLampArray(pos, nIntervalOfLamp);
}

void CMistLampArray::CreateLampArray(CPoint pos, int nIntervalOfLamp)
{
	m_nIntervalOfLamp = nIntervalOfLamp;
	CreateLampArray(pos);
}

void CMistLampArray::CreateLampArray(CPoint pos)
{
	for(int idx=0; idx < m_nNumOfLamp; idx++)
	{
		CMistLamp* pMistLampTemp = new CMistLamp(m_pParantWnd, m_nLampOnBitmapResourceId, m_nLampOffBitmapResourceId);
		m_arrayMistLamp.push_back(pMistLampTemp);
		m_arrayMistLamp[idx]->CreateMistLamp(pos.x + m_nIntervalOfLamp * idx, pos.y);
	}
}

void CMistLampArray::StartFlickerLamps()
{
	for(int idx=0; idx < m_nNumOfLamp; idx++)
	{
		m_arrayMistLamp[idx]->StartFlickerLamp();
	}
}

void CMistLampArray::StopFlickerLamps()
{
	for(int idx=0; idx < m_nNumOfLamp; idx++)
	{
		m_arrayMistLamp[idx]->StopFlickerLamp();
		m_arrayMistLamp[idx]->ChangeToLampOffCondition();
	}
}

void CMistLampArray::InvalidateLamps()
{
	for(int idx=0; idx < m_nNumOfLamp; idx++)
	{
		m_arrayMistLamp[idx]->Invalidate();
	}
}