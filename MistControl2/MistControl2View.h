
// MistControl2View.h : CMistControl2View 클래스의 인터페이스
//

#pragma once

#include <vector>
#include "resource.h"
#include "afxwin.h"
#include "afxcmn.h"
#include "afxext.h"
#include "BackGround.h"
#include "SetupButton.h"
#include "LampConditionButton.h"
#include "ControlModeButton.h"
#include "MistLampArray.h"
#include "Plot.h"
#include "MistListCtrl.h"
#include "SaveFileManager.h"
#include "TimerButton.h"
#include "IniFileManager.h"
#include "DlgCdmaSetup.h"
#include "DlgSerialSetup.h"
#include "ConnectImageBox.h"
#include "Connector.h"
#include "MistControl2Model.h"
#include "DlgEthernetSetup.h"
#include "DualImageButton.h"
#include "EthernetMistControlModel.h"
#include "CDMAMistControlModel.h"

using namespace std;

class CMistControl2View : public CFormView, public IView, public ITimerButtonReceiver
{
//변수
public:
	enum{
		IDD = IDD_MISTCONTROL2_FORM 
	};
	enum TimerId
	{
		ID_RECV_EXPIRED=1000,									//Ethernet 사용
		ID_RECV_TRANSMIT_SUCCESS_CHECK=1001			//CDMA 전송 완료 확인여부로 사용
	};
	enum{
		TIMER_TERM=120*1000				//120초
		//TIMER_TERM=3*1000				//3초
	};
private:
	MistControlModel* m_pModel;

	CFont m_font;
	CFont m_fontStatic;
	CTime m_curTime;

	CPoint m_curScrollPosition;

	CString m_strControllerPhoneNumber;
	CString m_strPcPhoneNumber;
	CString m_strRecvBuffer;

	CEdit m_editSendCriticalDistance;
	CEdit m_editBright;

	CBackGround m_backGround;

	CMistLampArray m_arrayMistLamp;
	CPlot m_plot;
	//CChartViewer m_plotMist;

	CIniFileManager m_iniFileManager;

	CControlModeButton m_btnControlMode;
	CSetupButton m_btnSetup;
	CButton m_btnSendCriticalDistance;
	CBitmapButton m_btnBrightUp;
	CBitmapButton m_btnBrightDown;
	CDualImageButton m_btnBaseBlink;
	CDualImageButton m_btnSeqBlink;
	CDualImageButton m_btnTotalBlink;

	CStatic m_stcCriticalDistance;
	CStatic m_stcVisibleDistance;
	CStatic m_stcCaptionCriticalDistance;

	CConnectImageBox m_stcConnectImage;

	CMistListCtrl m_listControlRecvData;

	CButton m_btnRecvCurrent;
	CTimerButton m_btnRecvCycleStart;
	CButton m_btnRecvCycleStop;
	CStatic m_stcRecvCycle;
	CSpinButtonCtrl m_spinRecvCycle;
	CEdit m_editRecvCycle;
	CEdit m_editSendTimer;

	CString m_strEditBright;
	int m_nBrightness;
	CString m_strRecvCycle;
	bool m_isInitialized;
protected: // serialization에서만 만들어집니다.
	CMistControl2View();
	virtual ~CMistControl2View();
	DECLARE_DYNCREATE(CMistControl2View)
// 특성입니다.
public:
	CMistControl2Doc* GetDocument() const;
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:		
	virtual void DoDataExchange(CDataExchange* pDX);   
	virtual void OnInitialUpdate();
	virtual void OnDraw(CDC* /*pDC*/);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
public:
	//IView 인터페이스 구현
	virtual void OnUpdateScreen(MistControlInfo mistControlInfo, bool bIsDateChange);
	virtual void OnUpdateErrorMsg(const CString& strErrMsg);
	virtual void OnUpdateTodaySaveData(const std::vector<MistControlInfo>& mistControlInfos);
	virtual void OnUpdateSendTimerSecond(int nSecond);
	virtual void OnUpdateSendStatus(CSetupButton::ButtonCondition buttonCondition);
	virtual void OnConnectSuccess(bool bSuccess);
	virtual void OnShowSendTimer(bool bShow);
	virtual void OnClose();

	//ITimerButtonReceiver 인터페이스 구현
	virtual void OnTimerButtonExpired();
protected:
	DECLARE_MESSAGE_MAP()
	
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnBnClickedButtonSetup();
	afx_msg void OnBnClickedButtonSendCriticalDistance();
	afx_msg void OnBnClickedButtonBrightUp();
	afx_msg void OnBnClickedButtonBrightDown();

	afx_msg void OnEnChangeEditBright();
	afx_msg void OnEthernetSetup();
	afx_msg void OnCDMASetup();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedBtnBaseBlink();
	afx_msg void OnBnClickedBtnTotalBlink();
	afx_msg void OnBnClickedBtnSeqBlink();
	afx_msg void OnBnClickedButtonRecvCycleStart();
	afx_msg void OnBnClickedButtonRecvCycleStop();
	afx_msg void OnBnClickedButtonRecvCurrent();
	afx_msg void OnDeltaposSpinRecvCycle(NMHDR *pNMHDR, LRESULT *pResult);
};

#ifndef _DEBUG  // MistControl2View.cpp의 디버그 버전
inline CMistControl2Doc* CMistControl2View::GetDocument() const
   { return reinterpret_cast<CMistControl2Doc*>(m_pDocument); }
#endif

