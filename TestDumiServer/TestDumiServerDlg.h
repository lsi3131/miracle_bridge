
// TestDumiServerDlg.h : 헤더 파일
//

#pragma once
#include "DumiServer.h"

// CTestDumiServerDlg 대화 상자
class CTestDumiServerDlg : public CDialogEx, public ISocketReceiver
{
private:
	DumiServer m_server;
	bool m_bServerStart;
// 생성입니다.
public:
	CTestDumiServerDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TESTDUMISERVER_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonServerStart();
	afx_msg void OnBnClickedButtonServerStop();
	afx_msg void OnBnClickedButtonSendMessage();
	afx_msg void OnBnClickedButtonClose();
	afx_msg LRESULT OnRecvData(TCHAR* pRecvData,int nLength);
public:
	void OnReceiveData(BYTE *pReceiveData, int nLength);
	CString m_strEditIP;
//	CEdit m_strEditPort;
	CString m_strEditPort;
	CString m_strEditRecv;
	CString m_strEditSend;
};
