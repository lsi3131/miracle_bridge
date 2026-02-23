#include "StdAfx.h"
#include "MainViewPtr.h"

CWnd* CMainViewPtr::m_pMainView=NULL;

CWnd* CMainViewPtr::Get()
{
	ASSERT(m_pMainView!=NULL);
	return m_pMainView;
}

void CMainViewPtr::Set(CWnd* pWnd)
{
	m_pMainView = pWnd;
}