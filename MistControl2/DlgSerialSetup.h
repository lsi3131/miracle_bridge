#pragma once
#include "afxwin.h"


// CDlgSerialSetup 대화 상자입니다.

class CDlgSerialSetup : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSerialSetup)
private:
	int m_nPort;
	int m_nBaudRate;
	int m_nPortComboBoxIndex;
	int m_nBaudRateComboBoxIndex;
	const static CString arrayComPort[15];
	const static CString arrayBaudRate[3];
	CComboBox m_cboPort;
	CComboBox m_cboBaudrate;
public:
	CDlgSerialSetup(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlgSerialSetup();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SERIAL_SETUP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSelchangeComboPort();
	afx_msg void OnSelchangeComboBaudrate();
	virtual BOOL OnInitDialog();

	void SetComPort(int nPortNum);
	int GetComPort();
	void SetBaudrate(int nBaudrate);
	int GetBaudrate();
};
