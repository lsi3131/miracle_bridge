
// DumiClientDlg.h : 헤더 파일
//

#pragma once
#include "DumiServer.h"

// CDumiClientDlg 대화 상자
class CDumiClientDlg : public CDialogEx, public ISocketReceiver
{
private:
	bool m_bIsConnect;
// 생성입니다.
public:
	CDumiClientDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.
	ChildSocket m_childSocket;
// 대화 상자 데이터입니다.
	enum { IDD = IDD_DUMICLIENT_DIALOG };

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
	afx_msg void OnBnClickedButtonSend();
	afx_msg void OnBnClickedButtonConnect();
	afx_msg void OnBnClickedButtonClose();
	CString m_strEditIP;
	CString m_strEditPort;
	CString m_strEditRecv;
	CString m_strEditSend;
public:
	virtual void OnReceiveData(BYTE *pReceiveData, int nLength);
};
