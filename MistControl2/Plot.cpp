#include "StdAfx.h"
#include "Plot.h"

const int CPlot::nMeterMax = 10000;
const int CPlot::nMinuteMax = 24*60;
const double CPlot::fPixelPerMeter = (double)PLOT_LENGTH_Y / (double)nMeterMax;
const double CPlot::fMeterPerPixel = (double)nMeterMax / (double)PLOT_LENGTH_Y;
const double CPlot::fPixelPerMinute = (double)PLOT_LENGTH_X / (double)nMinuteMax;
const double CPlot::fMinutePerPixel = (double)nMinuteMax / (double)PLOT_LENGTH_X;;

BEGIN_MESSAGE_MAP(CPlot, CStatic)
	ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

CPlot::CPlot(CWnd* pParantWnd, UINT nPlotBackGroundBitmapResourceId) :
	m_pParantWnd(pParantWnd),
	m_nYPosCriticalLine(-1)
{
	m_bitmapPlotBackGround.LoadBitmap(nPlotBackGroundBitmapResourceId);
	m_bitmapPlotBackGround.GetBitmap(&m_bitmapInfoPlotBackGround);
}

void CPlot::CreatePlot(CPoint pos)
{
	this->Create(NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP,
		CRect(pos.x, pos.y ,pos.x + m_bitmapInfoPlotBackGround.bmWidth, pos.y + m_bitmapInfoPlotBackGround.bmHeight), m_pParantWnd);
}

void CPlot::AddPointByTimeAndMeter(int nHour, int nMinute, int nMeter)
{
	int nTotalMinute = nHour * 60 + nMinute;
	int x = (int)MinuteToPixel(nTotalMinute);
	int y =  (int)MeterToPixel(nMeter);
	AddPoint(CPoint(x,y));
}

void CPlot::AddPointByTimeAndMeter(int nMinute, int nMeter)
{
	int x = (int)MinuteToPixel(nMinute);
	int y =  (int)MeterToPixel(nMeter);
	AddPoint(CPoint(x,y));
}

void CPlot::AddPoint(CPoint pos)
{
	int x = pos.x + PLOT_ZERO_POINT_X;
	int y = m_bitmapInfoPlotBackGround.bmHeight - pos.y - PLOT_ZERO_POINT_Y;
	m_point.push_back(CPoint(x,y));
}

void CPlot::SetCriticalLineByMeter(int nMeter)
{
	int y = (int)MeterToPixel(nMeter);
	SetCriticalLine(y);
}

void CPlot::SetCriticalLine(int yPos)
{
	m_nYPosCriticalLine = m_bitmapInfoPlotBackGround.bmHeight - yPos - PLOT_ZERO_POINT_Y;
}

void CPlot::DrawPlot()
{
	DrawPlotBackGround();
	DrawPlotLine();
	DrawPlotCriticalLine();
}

void CPlot::DrawPlotBackGround()
{
	//this->SetBitmap(m_bitmapPlotBackGround);
	CClientDC pDC(this);
	CDC memDC;
	memDC.CreateCompatibleDC(&pDC);
	CBitmap *oldbm;

	oldbm = memDC.SelectObject(&m_bitmapPlotBackGround);

	pDC.BitBlt(0, 0, m_bitmapInfoPlotBackGround.bmWidth, m_bitmapInfoPlotBackGround.bmHeight, 
		&memDC,0, 0, SRCCOPY);

	memDC.SelectObject(oldbm);
	memDC.DeleteDC();
}

void CPlot::DrawPlotLine()
{
	if(m_point.size() > 1)
	{
		CDC *pDC;
		pDC = this->GetDC();
		CPen pen, *pOldPen;
		pen.CreatePen(PS_SOLID,1,RGB(255,0,0));
		pOldPen = pDC->SelectObject(&pen);
		for(std::vector<CPoint>::size_type i=0; i < m_point.size() -1 ; i++)
		{
			pDC->MoveTo(m_point[i]);
			pDC->LineTo(m_point[i+1]);
		}
		pen.DeleteObject();
		pDC->SelectObject(&pOldPen);
		ReleaseDC(pDC);
	}
}

void CPlot::DrawPlotCriticalLine()
{
	if(m_nYPosCriticalLine != -1)
	{
		CDC *pDC;
		pDC = this->GetDC();
		CPen pen, *pOldPen;
		pen.CreatePen(PS_SOLID,2,RGB(255,0,0));
		pOldPen = pDC->SelectObject(&pen);
		pDC->MoveTo(PLOT_ZERO_POINT_X, m_nYPosCriticalLine);
		pDC->LineTo(PLOT_END_POINT_X, m_nYPosCriticalLine);
		pen.DeleteObject();
		pDC->SelectObject(&pOldPen);
		ReleaseDC(pDC);
	}
}

HBRUSH CPlot::CtlColor(CDC* pDC, UINT /*nCtlColor*/)
{
	DrawPlot();
	return NULL;
}

void CPlot::ClearPlot()
{
	m_point.clear();
	this->Invalidate();
	//m_point.empty();
}

double CPlot::PixelToMeter(double fPixel)
{
	return fMeterPerPixel * fPixel;
}

double CPlot::MeterToPixel(double fMeter)
{
	return fPixelPerMeter * fMeter;
}

double CPlot::PixelToMinute(double fPixel)
{
	return fMinutePerPixel * fPixel;
}

double CPlot::MinuteToPixel(double fMinute)
{
	return fPixelPerMinute * fMinute;
}