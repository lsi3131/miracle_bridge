#pragma once
#include "afxwin.h"
#include "Connector.h"
#include "IniFileManager.h"
// CDlgCdmaSetup 대화 상자입니다.

class CDlgCdmaSetup : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgCdmaSetup)
private:
	const static CString arrayComPort[];
	const static CString arrayBaudRate[];
private:
	CEdit m_editPcPhoneNum;
	CEdit m_editControllerPhoneNum;
	CComboBox m_cboPort;
	CComboBox m_cboBaudrate;
public:
	CDlgCdmaSetup();   // 표준 생성자입니다.
	enum { IDD = IDD_DIALOG_CDMA_SETUP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();
private:
	int GetCurSelCboComPort();
	int GetCurSelCboBaudRate();

	DECLARE_MESSAGE_MAP()
	afx_msg void OnBnClickedButtonOk();
	
};
