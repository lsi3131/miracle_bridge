#pragma once
#include <vector>

class CPlot : public CStatic
{
public:
	//현재 그래프 이미지의 (0,0)의 픽셀 좌표 상수.
	enum PlotPixelPoint{
		PLOT_ZERO_POINT_X=77,
		PLOT_ZERO_POINT_Y=50,
		PLOT_END_POINT_X=550,
		PLOT_END_POINT_Y=25,
		PLOT_LENGTH_Y = 450,
		PLOT_LENGTH_X = 477
	};

	const static int nMeterMax;
	const static int nMinuteMax;
	const static double fPixelPerMeter;
	const static double fMeterPerPixel;
	const static double fPixelPerMinute;
	const static double fMinutePerPixel;
private:
	CWnd* m_pParantWnd;
	CBitmap m_bitmapPlotBackGround;
	BITMAP m_bitmapInfoPlotBackGround;
	std::vector<CPoint> m_point; 
	int m_nYPosCriticalLine;
public:
	CPlot(CWnd* pParantWnd, UINT nPlotBackGroundBitmapResourceId);
	void CreatePlot(CPoint pos);
	
	void AddPointByTimeAndMeter(int nHour, int nMinute, int nMeter);
	void AddPointByTimeAndMeter(int nMinute, int nMeter);
	void AddPoint(CPoint pos);

	void SetCriticalLineByMeter(int nMeter);
	void SetCriticalLine(int yPos);

	void DrawPlot();
	void DrawPlotLine();
	void DrawPlotCriticalLine();
	void DrawPlotBackGround();

	double PixelToMeter(double fPixel);
	double MeterToPixel(double fMeter);
	double PixelToMinute(double fPixel);
	double MinuteToPixel(double fMinute);

	void ClearPlot();

	DECLARE_MESSAGE_MAP()
	afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
private:
	
};

