// DlgCdmaSetup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MistControl2.h"
#include "DlgCdmaSetup.h"
#include "afxdialogex.h"


// CDlgCdmaSetup 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlgCdmaSetup, CDialogEx)

BEGIN_MESSAGE_MAP(CDlgCdmaSetup, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_OK, &CDlgCdmaSetup::OnBnClickedButtonOk)
END_MESSAGE_MAP()

const CString CDlgCdmaSetup::arrayComPort[] =
{
	_T("1"),
	_T("2"),
	_T("3"),
	_T("4"),
	_T("5"),
	_T("6"),
	_T("7"),
	_T("8"),
	_T("9"),
	_T("10"),
	_T("11"),
	_T("12"),
	_T("13"),
	_T("14"),
	_T("15")
};
const CString CDlgCdmaSetup::arrayBaudRate[] = 
{
	_T("9600"),
	_T("19200"),
	_T("115200"),
};

CDlgCdmaSetup::CDlgCdmaSetup()
	: CDialogEx(CDlgCdmaSetup::IDD, NULL)
{

}

void CDlgCdmaSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_PC_PHONE_NUM, m_editPcPhoneNum);
	DDX_Control(pDX, IDC_EDIT_CONTROLLER_PHONE_NUM, m_editControllerPhoneNum);
	DDX_Control(pDX, IDC_COMBO_PORT, m_cboPort);
	DDX_Control(pDX, IDC_COMBO_BAUDRATE, m_cboBaudrate);
}


BOOL CDlgCdmaSetup::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	m_editPcPhoneNum.SetWindowText(CurrentInitFileInfo::Get().GetPCPhoneNum());
	m_editControllerPhoneNum.SetWindowText(CurrentInitFileInfo::Get().GetControllerPhoneNum());

	m_cboPort.ResetContent();
	for(int i=0; i < sizeof(arrayComPort) / sizeof(arrayComPort[0]); i++)
	{
		int nIdx=m_cboPort.AddString(_T("COM")+arrayComPort[i]);
		m_cboPort.SetItemData(nIdx, _ttoi(arrayComPort[i]));
		if(_ttoi(arrayComPort[i])==CurrentInitFileInfo::Get().GetConnectInfo().GetComPort()){
			m_cboPort.SetCurSel(i);
		}
	}

	m_cboBaudrate.ResetContent();
	for(int i=0; i < sizeof(arrayBaudRate) / sizeof(arrayBaudRate[0]); i++)
	{
		m_cboBaudrate.AddString(arrayBaudRate[i]);
		if(_ttoi(arrayBaudRate[i])==CurrentInitFileInfo::Get().GetConnectInfo().GetBaudrate()){
			m_cboBaudrate.SetCurSel(i);
		}
	}

	return TRUE; 
}

void CDlgCdmaSetup::OnBnClickedButtonOk()
{
	ConnectInfo connectInfo = CurrentInitFileInfo::Get().GetConnectInfo();
	connectInfo.SetComPort(GetCurSelCboComPort());
	TRACE(_T("%d\n"),GetCurSelCboBaudRate());
	connectInfo.SetBaudrate(GetCurSelCboBaudRate());

	CString strPCPhoneNum;
	CString strControllerPhoneNum;
	m_editPcPhoneNum.GetWindowText(strPCPhoneNum);
	m_editControllerPhoneNum.GetWindowText(strControllerPhoneNum);
	
	CurrentInitFileInfo::Get().SetConnectInfo(connectInfo);
	CurrentInitFileInfo::Get().SetPCPhoneNum(strPCPhoneNum);
	CurrentInitFileInfo::Get().SetControllerPhoneNum(strControllerPhoneNum);

	CIniFileManager::Write(CurrentInitFileInfo::Get());

	CDialogEx::OnOK();
}

int CDlgCdmaSetup::GetCurSelCboComPort()
{
	return (int)m_cboPort.GetItemData(m_cboPort.GetCurSel());
}

int CDlgCdmaSetup::GetCurSelCboBaudRate()
{
	CString strBaudrate;
	m_cboBaudrate.GetLBText(m_cboBaudrate.GetCurSel(),strBaudrate);
	return _ttoi(strBaudrate);
}
