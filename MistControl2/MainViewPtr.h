#pragma once
#include "StdAfx.h"

class CMainViewPtr
{
private:
	static CWnd* m_pMainView;
public:
	static CWnd* Get();
	static void Set(CWnd* pWnd);
};