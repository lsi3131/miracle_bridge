#pragma once
#include "afxcmn.h"
#include "Common.h"
#include "MistControlInfo.h"
#include <vector>
#include <set>

struct SListCtrlRecord
{
	CString strTime;
	CString strVisibleDistance;
	CString nCriticalDistance;
	bool bIsAuto;
	bool bIsLampOn;
};

class CMistListCtrl : public CListCtrl
{
private:
	int m_nCurMaxRow;
	std::set<int> m_setErrorRow;
public:
	CMistListCtrl(void);
	void ClearAllRecord();
	void InitColumn();
	void AddRecord(MistControlInfo listControlRecord);
	void AddErrorRecord(CString strErrorMsg);

	DECLARE_MESSAGE_MAP()
	afx_msg void OnNMCustomdraw(NMHDR *pNMHDR, LRESULT *pResult);
};

