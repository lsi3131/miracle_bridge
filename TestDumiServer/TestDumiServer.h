
// TestDumiServer.h : PROJECT_NAME 응용 프로그램에 대한 주 헤더 파일입니다.
//

#pragma once

inline CString ConvertMultibyteToUnicode(char* pMultiByte)
{
	int nLen = strlen(pMultiByte);

	WCHAR *pWideChar = new WCHAR[nLen+1];
	memset(pWideChar,0x00, (nLen)*sizeof(WCHAR));
	pWideChar[nLen]=NULL;
	MultiByteToWideChar(CP_ACP, 0,(LPCSTR)pMultiByte,-1,pWideChar, nLen);
	CString strUnicode;
	strUnicode.Format(_T("%s"), pWideChar);
	delete []pWideChar;

	return strUnicode;
}

#ifndef __AFXWIN_H__
	#error "PCH에 대해 이 파일을 포함하기 전에 'stdafx.h'를 포함합니다."
#endif

#include "resource.h"		// 주 기호입니다.


// CTestDumiServerApp:
// 이 클래스의 구현에 대해서는 TestDumiServer.cpp을 참조하십시오.
//

class CTestDumiServerApp : public CWinApp
{
public:
	CTestDumiServerApp();

// 재정의입니다.
public:
	virtual BOOL InitInstance();

// 구현입니다.

	DECLARE_MESSAGE_MAP()
};

extern CTestDumiServerApp theApp;