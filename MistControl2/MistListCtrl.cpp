#include "StdAfx.h"
#include "MistListCtrl.h"


BEGIN_MESSAGE_MAP(CMistListCtrl, CListCtrl)
	ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, &CMistListCtrl::OnNMCustomdraw)
END_MESSAGE_MAP()

CMistListCtrl::CMistListCtrl(void) : 
	m_nCurMaxRow(0)
{
}

void CMistListCtrl::InitColumn()
{
	LV_COLUMN lvcolumn;
	TCHAR *lpszListColumn[] = {_T("시간"),_T("가시거리"),_T("임계거리"),_T("제어모드"),_T("램프상태")};
	int nWidth[] = {170,60,60,60,60};
	for(int i=0;i<_countof(nWidth);i++)
	{
		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
		lvcolumn.fmt = LVCFMT_CENTER;
		lvcolumn.pszText = lpszListColumn[i];
		lvcolumn.iSubItem = i;
		lvcolumn.cx = nWidth[i];
		this->InsertColumn(i,&lvcolumn);
	}
}
void CMistListCtrl::AddRecord(MistControlInfo cotrollerMsg)
{
	CString strTime;
	CString strVisbleDistance;
	CString strCriticalDistance;

	strTime.Format("%d년 %d월 %d일 %d시 %d분"
		, cotrollerMsg.GetYear()
		, cotrollerMsg.GetMonth()
		, cotrollerMsg.GetDay()
		, cotrollerMsg.GetHour()
		, cotrollerMsg.GetMinute());

	strVisbleDistance.Format("%d",cotrollerMsg.GetVisibleDistance1());
	strCriticalDistance.Format("%d",cotrollerMsg.GetCritialDistance());

	LV_ITEM lvitem;
	lvitem.mask = LVIF_TEXT;
	lvitem.iItem=m_nCurMaxRow;
	lvitem.iSubItem = 0;
	lvitem.pszText= (LPSTR)(LPCTSTR)strTime;
	this->InsertItem(&lvitem);

	lvitem.mask = LVIF_TEXT;
	lvitem.iItem=m_nCurMaxRow;
	lvitem.iSubItem = 1;
	lvitem.pszText= (LPSTR)(LPCTSTR)strVisbleDistance;
	this->SetItem(&lvitem);

	lvitem.mask = LVIF_TEXT;
	lvitem.iItem=m_nCurMaxRow;
	lvitem.iSubItem = 2;
	lvitem.pszText= (LPSTR)(LPCTSTR)strCriticalDistance;
	this->SetItem(&lvitem);

	lvitem.mask = LVIF_TEXT;
	lvitem.iItem=m_nCurMaxRow;
	lvitem.iSubItem = 3;
	if(cotrollerMsg.IsAuto())
	{
		lvitem.pszText= _T("자동");
	}
	else
	{
		lvitem.pszText= _T("수동");
	}
	this->SetItem(&lvitem);

	CString strLampBrightness = IntToString(cotrollerMsg.GetLampBrightness());
	lvitem.mask = LVIF_TEXT;
	lvitem.iItem=m_nCurMaxRow;
	lvitem.iSubItem = 4;
	
	lvitem.pszText= (LPSTR)(LPCTSTR)strLampBrightness;
	this->SetItem(&lvitem);

	EnsureVisible(m_nCurMaxRow,true);
	m_nCurMaxRow++;
}


void CMistListCtrl::AddErrorRecord(CString strErrorMsg)
{
	LV_ITEM lvitem;
	lvitem.mask = LVIF_TEXT;
	lvitem.iItem=m_nCurMaxRow;
	lvitem.iSubItem = 0;
	lvitem.pszText= (LPSTR)(LPCTSTR)strErrorMsg;
	this->InsertItem(&lvitem);

	m_setErrorRow.insert(m_nCurMaxRow);
	EnsureVisible(m_nCurMaxRow,true);
	m_nCurMaxRow++;
}

void CMistListCtrl::ClearAllRecord()
{
	m_setErrorRow.clear();
	m_nCurMaxRow=0;
	this->DeleteAllItems();
}

void CMistListCtrl::OnNMCustomdraw(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DWORD_PTR nRow=0;
	std::set<int>::iterator findIter;
	NMLVCUSTOMDRAW *pLVCD = (NMLVCUSTOMDRAW*)pNMHDR;
	*pResult = 0;
	switch(pLVCD->nmcd.dwDrawStage)
	{
	case CDDS_PREPAINT:
		*pResult = CDRF_NOTIFYITEMDRAW;
		break;
	case CDDS_ITEMPREPAINT :
		 nRow = pLVCD->nmcd.dwItemSpec;
		 findIter = m_setErrorRow.find((int)nRow);
		 if(findIter != m_setErrorRow.end())
		 {
			 pLVCD->clrText = RGB(255, 0, 0); // 텍스트 색 지정
			 pLVCD->clrTextBk = RGB(255, 255, 255); // 텍스트 배경색 지정
		 }
		*pResult = CDRF_DODEFAULT;
		break;
	default:
		*pResult = CDRF_DODEFAULT;
		break;
	}
}

