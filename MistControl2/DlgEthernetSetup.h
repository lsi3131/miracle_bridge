#pragma once
#include "resource.h"
#include "Common.h"
// CDlgEthernetSetup 대화 상자입니다.

class CDlgEthernetSetup : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgEthernetSetup)
private:
	CIPAddressCtrl m_ipAddress;
	CEdit m_editPort;
public:
	CDlgEthernetSetup(CString strIP, int nPort);   // 표준 생성자입니다.
	virtual ~CDlgEthernetSetup();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_ETHERNET_SETUP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
public:
	CString m_strIP;
	int m_nPort;
	afx_msg void OnBnClickedButtonConnect();
};
