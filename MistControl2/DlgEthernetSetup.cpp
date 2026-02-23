// DlgEthernetSetup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "DlgEthernetSetup.h"
#include "afxdialogex.h"


// CDlgEthernetSetup 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlgEthernetSetup, CDialogEx)

CDlgEthernetSetup::CDlgEthernetSetup(CString strIP, int nPort)
	: CDialogEx(CDlgEthernetSetup::IDD, NULL),
	m_strIP(strIP),
	m_nPort(nPort)
{

}

CDlgEthernetSetup::~CDlgEthernetSetup()
{
}

BOOL CDlgEthernetSetup::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	m_ipAddress.SetWindowText(m_strIP);
	m_editPort.SetWindowText(IntToString(m_nPort));
	return TRUE;
}

void CDlgEthernetSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_IPADDRESS, m_ipAddress);
	DDX_Control(pDX, IDC_EDIT_PORT, m_editPort);
}



BEGIN_MESSAGE_MAP(CDlgEthernetSetup, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_CONNECT, &CDlgEthernetSetup::OnBnClickedButtonConnect)
END_MESSAGE_MAP()


// CDlgEthernetSetup 메시지 처리기입니다.


void CDlgEthernetSetup::OnBnClickedButtonConnect()
{
	CString strPort;
	CString strIp;
	m_editPort.GetWindowText(strPort);
	m_ipAddress.GetWindowText(strIp);

	m_strIP = strIp;
	m_nPort = _ttoi(strPort);
	
	CDialogEx::OnOK();
}
