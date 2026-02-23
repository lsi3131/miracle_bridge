// DlgSerialSetup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MistControl2.h"
#include "DlgSerialSetup.h"
#include "afxdialogex.h"

const CString CDlgSerialSetup::arrayComPort[15] =
{
	_T("COM1"),
	_T("COM2"),
	_T("COM3"),
	_T("COM4"),
	_T("COM5"),
	_T("COM6"),
	_T("COM7"),
	_T("COM8"),
	_T("COM9"),
	_T("COM10"),
	_T("COM11"),
	_T("COM12"),
	_T("COM13"),
	_T("COM14"),
	_T("COM15")
};
const CString CDlgSerialSetup::arrayBaudRate[3] = 
{
	_T("9600"),
	_T("19200"),
	_T("115200"),
};

// CDlgSerialSetup 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlgSerialSetup, CDialogEx)

BEGIN_MESSAGE_MAP(CDlgSerialSetup, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_PORT, &CDlgSerialSetup::OnSelchangeComboPort)
	ON_CBN_SELCHANGE(IDC_COMBO_BAUDRATE, &CDlgSerialSetup::OnSelchangeComboBaudrate)
END_MESSAGE_MAP()

CDlgSerialSetup::CDlgSerialSetup(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSerialSetup::IDD, pParent),
	m_nPort(1),
	m_nBaudRate(9600),
	m_nPortComboBoxIndex(0),
	m_nBaudRateComboBoxIndex(0)
{

}

CDlgSerialSetup::~CDlgSerialSetup()
{
}

void CDlgSerialSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_PORT, m_cboPort);
	DDX_Control(pDX, IDC_COMBO_BAUDRATE, m_cboBaudrate);
}

BOOL CDlgSerialSetup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_cboPort.ResetContent();
	for(int i=0; i < sizeof(arrayComPort) / sizeof(arrayComPort[0]); i++)
	{
		m_cboPort.AddString(arrayComPort[i]);
	}
	m_cboPort.SetCurSel(m_nPortComboBoxIndex);

	m_cboBaudrate.ResetContent();
	for(int i=0; i < sizeof(arrayBaudRate) / sizeof(arrayBaudRate[0]); i++)
	{
		m_cboBaudrate.AddString(arrayBaudRate[i]);
	}
	m_cboBaudrate.SetCurSel(m_nBaudRateComboBoxIndex);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

// CDlgSerialSetup 메시지 처리기입니다.


void CDlgSerialSetup::OnSelchangeComboPort()
{
	CString strComPort;
	int idx = m_cboPort.GetCurSel();
	m_cboPort.GetLBText(idx, strComPort);
	m_nPort = _ttoi(strComPort.Mid(3));
}


void CDlgSerialSetup::OnSelchangeComboBaudrate()
{
	CString strBaudrate;
	int idx = m_cboBaudrate.GetCurSel();
	m_cboBaudrate.GetLBText(idx, strBaudrate);
	m_nBaudRate = _ttoi(strBaudrate);
}

void CDlgSerialSetup::SetComPort(int nPortNum)
{
	for(int i=0; i < sizeof(arrayComPort) / sizeof(arrayComPort[0]); i++)
	{
		if(_ttoi(arrayComPort[i].Mid(3))==nPortNum)
		{
			m_nPort = _ttoi(arrayComPort[i].Mid(3));
			m_nPortComboBoxIndex = i;
			return;
		}
	}
	m_nPort = _ttoi(arrayComPort[0].Mid(3));
	m_nPortComboBoxIndex = 0;
}

void CDlgSerialSetup::SetBaudrate(int nBaudrate)
{
	for(int i=0; i < sizeof(arrayBaudRate) / sizeof(arrayBaudRate[0]); i++)
	{
		if(_ttoi(arrayBaudRate[i])==nBaudrate)
		{
			m_nBaudRate = _ttoi(arrayBaudRate[i]);
			m_nBaudRateComboBoxIndex = i;
			return;
		}
	}
	m_nBaudRate = _ttoi(arrayBaudRate[0]);
	m_nBaudRateComboBoxIndex = 0;
}

int CDlgSerialSetup::GetComPort()
{
	return m_nPort;
}

int CDlgSerialSetup::GetBaudrate()
{
	return m_nBaudRate;
}

