#pragma once
#include <vector>
#include <list>
#include "MistLamp.h"

class CMistLampArray
{
private:
	CPoint m_pos;
	int m_nNumOfLamp;
	int m_nIntervalOfLamp;
	CWnd* m_pParantWnd;
	UINT m_nLampOnBitmapResourceId;
	UINT m_nLampOffBitmapResourceId;
public:
	std::vector<CMistLamp*> m_arrayMistLamp;

	CMistLampArray(CWnd* pParantWnd, UINT nLampOnBitmapResourceId, UINT nLampOffBitmapResourceId, int nIntervalOfLamp=50, int nNumOfLamp=1);
	~CMistLampArray();

	void CreateLampArray(CPoint pos, int nIntervalOfLamp, int nNumOfLamp);
	void CreateLampArray(CPoint pos, int nIntervalOfLamp);
	void CreateLampArray(CPoint pos);

	void StartFlickerLamps();
	void StopFlickerLamps();

	void InvalidateLamps();
};

