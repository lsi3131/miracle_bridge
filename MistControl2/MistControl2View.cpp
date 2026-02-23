#include "stdafx.h"
#include "MistControl2.h"
#include "MistControl2Doc.h"
#include "MistControl2View.h"
#include "MainFrm.h"
#include "MainViewPtr.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CMistControl2View, CFormView)

BEGIN_MESSAGE_MAP(CMistControl2View, CFormView)
	ON_WM_CREATE()
	ON_WM_TIMER()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BUTTON_SETUP, &CMistControl2View::OnBnClickedButtonSetup)
	ON_BN_CLICKED(IDC_BUTTON_SEND_CRITICAL_DISTANCE, &CMistControl2View::OnBnClickedButtonSendCriticalDistance)
	ON_BN_CLICKED(IDC_BUTTON_BRIGHT_UP, &CMistControl2View::OnBnClickedButtonBrightUp)
	ON_BN_CLICKED(IDC_BUTTON_BRIGHT_DOWN, &CMistControl2View::OnBnClickedButtonBrightDown)
	ON_EN_CHANGE(IDC_EDIT_BRIGHT, &CMistControl2View::OnEnChangeEditBright)
	ON_COMMAND(IDM_ETHERNET_SETUP, &CMistControl2View::OnEthernetSetup)
	ON_COMMAND(IDM_CDMA_SETUP, &CMistControl2View::OnCDMASetup)
	ON_WM_TIMER()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_BASE_BLINK, &CMistControl2View::OnBnClickedBtnBaseBlink)
	ON_BN_CLICKED(IDC_BTN_TOTAL_BLINK, &CMistControl2View::OnBnClickedBtnTotalBlink)
	ON_BN_CLICKED(IDC_BTN_SEQ_BLINK, &CMistControl2View::OnBnClickedBtnSeqBlink)
	ON_BN_CLICKED(IDC_BUTTON_RECV_CYCLE_START, &CMistControl2View::OnBnClickedButtonRecvCycleStart)
	ON_BN_CLICKED(IDC_BUTTON_RECV_CYCLE_STOP, &CMistControl2View::OnBnClickedButtonRecvCycleStop)
	ON_BN_CLICKED(IDC_BUTTON_RECV_CURRENT, &CMistControl2View::OnBnClickedButtonRecvCurrent)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RECV_CYCLE, &CMistControl2View::OnDeltaposSpinRecvCycle)
END_MESSAGE_MAP()


CMistControl2View::CMistControl2View()
	: CFormView(CMistControl2View::IDD)
	, m_btnSetup(IDB_BITMAP_SETUP, IDB_BITMAP_TRANSMIT, IDB_BITMAP_TRANSMIT_ERROR)
	, m_btnControlMode(IDB_BITMAP_AUTO, IDB_BITMAP_MANUAL)
	//, m_backGround(this, IDB_BITMAP_BASE_BACKGROUND2, IDB_BITMAP_MIST_BACKGROUND2)
	, m_backGround(this, IDB_BITMAP_BASE_BACKGROUND, IDB_BITMAP_MIST_BACKGROUND)
	, m_arrayMistLamp(this, IDB_BITMAP_MISTLAMP_ON, IDB_BITMAP_MISTLAMP_OFF)
	, m_plot(this, IDB_BITMAP_PLOT2)
	, m_stcConnectImage(this, IDB_BITMAP_CONNECTING, IDB_BITMAP_DISCONNECTED)
	, m_nBrightness(0)
	, m_btnBaseBlink(IDB_BITMAP_BLINK_BASE_OFF,IDB_BITMAP_BLINK_BASE_ON)
	, m_btnTotalBlink(IDB_BITMAP_BLINK_TOTAL_OFF,IDB_BITMAP_BLINK_TOTAL_ON)
	, m_btnSeqBlink(IDB_BITMAP_BLINK_SEQ_OFF,IDB_BITMAP_BLINK_SEQ_ON)
	, m_btnRecvCycleStart(this)
	, m_isInitialized(false)
{
	m_curTime = CTime::GetCurrentTime();
	m_strEditBright = _T("");
	//m_pModel = new CEthernetMistControlModel(this);
	m_pModel = new CDMAMistControlModel(this);
}

CMistControl2View::~CMistControl2View()
{
	delete m_pModel;
}


void CMistControl2View::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_CRITICAL, m_stcCriticalDistance);
	DDX_Control(pDX, IDC_STATIC_VISIBLE, m_stcVisibleDistance);
	DDX_Control(pDX, IDC_STATIC_CAPTION_CRITICAL_DISTANCE, m_stcCaptionCriticalDistance);
	DDX_Control(pDX, IDC_STATIC_CONNECT, m_stcConnectImage);

	DDX_Control(pDX, IDC_BUTTON_CONTROL_MODE, m_btnControlMode);
	DDX_Control(pDX, IDC_BUTTON_SETUP, m_btnSetup);
	DDX_Control(pDX, IDC_BUTTON_SEND_CRITICAL_DISTANCE, m_btnSendCriticalDistance);
	DDX_Control(pDX, IDC_BUTTON_BRIGHT_UP, m_btnBrightUp);
	DDX_Control(pDX, IDC_BUTTON_BRIGHT_DOWN, m_btnBrightDown);

	DDX_Control(pDX, IDC_LISTCONTROL_RECEIVE_DATA, m_listControlRecvData);
	DDX_Control(pDX, IDC_EDIT_SEND_CRITICAL_DISTANCE, m_editSendCriticalDistance);
	DDX_Control(pDX, IDC_EDIT_BRIGHT, m_editBright);

	DDX_Text(pDX, IDC_EDIT_BRIGHT, m_strEditBright);
	DDX_Control(pDX, IDC_BTN_BASE_BLINK, m_btnBaseBlink);
	DDX_Control(pDX, IDC_BTN_SEQ_BLINK, m_btnSeqBlink);
	DDX_Control(pDX, IDC_BTN_TOTAL_BLINK, m_btnTotalBlink);
	DDX_Control(pDX, IDC_BUTTON_RECV_CURRENT, m_btnRecvCurrent);
	DDX_Control(pDX, IDC_BUTTON_RECV_CYCLE_START, m_btnRecvCycleStart);
	DDX_Control(pDX, IDC_BUTTON_RECV_CYCLE_STOP, m_btnRecvCycleStop);
	DDX_Control(pDX, IDC_STATIC_RECV_CYCLE, m_stcRecvCycle);
	DDX_Control(pDX, IDC_SPIN_RECV_CYCLE, m_spinRecvCycle);
	DDX_Control(pDX, IDC_EDIT_RECV_CYCLE, m_editRecvCycle);
	DDX_Control(pDX, IDC_EDIT_SEND_TIMER, m_editSendTimer);

	m_isInitialized = true;
}

int CMistControl2View::OnCreate(LPCREATESTRUCT lpCreateStruct)
{	
	if (CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;

	return 0;
}

BOOL CMistControl2View::PreCreateWindow(CREATESTRUCT& cs)
{
	return CFormView::PreCreateWindow(cs);
}

void CMistControl2View::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();	
	CMainViewPtr::Set(this);
	m_btnSeqBlink.ShowWindow(SW_HIDE);
	m_btnTotalBlink.ShowWindow(SW_HIDE);
	m_btnBaseBlink.ShowWindow(SW_HIDE);

	CSize scrollSize(0,0);
	SetScrollSizes(MM_TEXT,scrollSize);

	m_listControlRecvData.InitColumn();

	m_font.CreatePointFont(370, _T("궁서"));
	//m_fontStatic.CreatePointFont(100,_T("HY수평선B"));
	m_fontStatic.CreatePointFont(100,_T("맑은 고딕"));
	//m_fontStatic.CreatePointFont(105,_T("HY견고딕"));

	m_stcCriticalDistance.SetFont(&m_font);
	m_stcVisibleDistance.SetFont(&m_font);

	m_editBright.SetFont(&m_font);
	m_editBright.SetLimitText(1);

	m_editSendCriticalDistance.SetLimitText(5);
	
	m_btnSendCriticalDistance.SetFont(&m_fontStatic);
	m_btnBrightUp.SetFont(&m_fontStatic);
	m_btnBrightDown.SetFont(&m_fontStatic);
	m_stcCaptionCriticalDistance.SetFont(&m_fontStatic);
	m_editSendTimer.SetFont(&m_font);

	m_stcCriticalDistance.MoveWindow(120 ,680 ,200, 55);
	m_stcVisibleDistance.MoveWindow(910 ,680 ,200, 55);

	m_arrayMistLamp.CreateLampArray(CPoint(180,420),100,10);
	m_plot.CreatePlot(CPoint(1310,50));

	m_btnControlMode.MoveTo(570,670);
	m_editBright.MoveWindow(605,837,43,65);
	m_btnBrightUp.MoveWindow(670,830,60,35);
	m_btnBrightDown.MoveWindow(670,879,60,35);
	m_btnSetup.MoveTo(1000,775);
	m_editSendTimer.MoveWindow(1180, 865, 80, 55); 
	m_stcConnectImage.MoveTo(70,775);
	m_editSendTimer.ShowWindow(SW_HIDE);

	m_btnSeqBlink.MoveTo(290,775);
	m_btnTotalBlink.MoveTo(290,825);	
	m_btnBaseBlink.MoveTo(290,875);
	
	m_btnBrightUp.LoadBitmaps(IDB_BITMAP_UP);
	m_btnBrightUp.SizeToContent();
	m_btnBrightDown.LoadBitmaps(IDB_BITMAP_DOWN);
	m_btnBrightDown.SizeToContent();

	m_editBright.SetWindowText(IntToString(m_nBrightness));

	m_pModel->LoadTodaySaveData();								//오늘 저장 데이터 Load 및 컨트롤 초기화 
	m_pModel->Connect(CurrentInitFileInfo::Get().GetConnectInfo());

	m_editRecvCycle.SetLimitText(4);
	m_editRecvCycle.SetWindowText(IntToString(CurrentInitFileInfo::Get().GetRecvCycle()));

	ResizeParentToFit(FALSE);
}


/**
	Static Box 컨트롤 색을 투명으로 설정한다.
*/
HBRUSH CMistControl2View::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);

	switch(nCtlColor)
	{
	case CTLCOLOR_STATIC:
			pDC->SetTextColor(RGB(0, 0, 0));
			pDC->SetBkMode(TRANSPARENT);
			return (HBRUSH)GetStockObject(NULL_BRUSH);;
	}
	return hbr;
}

BOOL CMistControl2View::PreTranslateMessage(MSG* pMsg)
{
	MistControlInfo mistLightControllerMsg;

	if(pMsg->message==WM_KEYDOWN)
	{
	}
	return CFormView::PreTranslateMessage(pMsg);
}

void CMistControl2View::OnDraw(CDC* pDC)
{
	if (!m_isInitialized)
	{
		return;
	}
	m_curScrollPosition = this->GetScrollPosition();
	m_backGround.DrawBackGround(m_curScrollPosition);
	m_btnSetup.Invalidate();
	m_btnControlMode.Invalidate();
	m_arrayMistLamp.InvalidateLamps();
	//m_plotMist.Invalidate();
	m_plot.Invalidate();
	m_stcConnectImage.Invalidate();

	m_stcCriticalDistance.Invalidate();
	m_stcVisibleDistance.Invalidate();
	m_stcCaptionCriticalDistance.Invalidate();
	m_listControlRecvData.Invalidate();
	m_editSendCriticalDistance.Invalidate();
	m_btnSendCriticalDistance.Invalidate();
	m_btnBrightUp.Invalidate();
	m_btnBrightDown.Invalidate();
	m_editBright.Invalidate();

	m_btnBaseBlink.Invalidate();
	m_btnTotalBlink.Invalidate();
	m_btnSeqBlink.Invalidate();

	m_btnRecvCycleStart.Invalidate();
	m_btnRecvCycleStop.Invalidate();
	m_btnRecvCurrent.Invalidate();

	m_editRecvCycle.Invalidate();
	m_stcRecvCycle.Invalidate();
	m_spinRecvCycle.Invalidate();
	m_editSendTimer.Invalidate();
}

/**
	mistControlInfo의 데이터로 화면을 Update하고 리스트 및 그래프를 Update한다.
*/
void CMistControl2View::OnUpdateScreen(MistControlInfo mistControlInfo,bool bIsDateChange)
{
	m_stcCriticalDistance.SetWindowText(IntToString(mistControlInfo.GetCritialDistance()));
	m_stcVisibleDistance.SetWindowText(IntToString(mistControlInfo.GetVisibleDistance1()));
	m_editBright.SetWindowText(IntToString(mistControlInfo.GetLampBrightness()));
	if(mistControlInfo.IsAuto()){
		m_btnControlMode.ChangeToAutoCondition();
	}
	else{
		m_btnControlMode.ChangeToManualCondition();
	}

	if(mistControlInfo.GetLampBrightness() > 0){						//램프밝기가 1 이상이면 안개제어등을 켠다.
		m_backGround.ChangeToMistCondition();
		m_arrayMistLamp.StartFlickerLamps();
	}
	else{																	//램프밝기가 0이면 끈다.
		m_backGround.ChangeToBaseCondition();
		m_arrayMistLamp.StopFlickerLamps();
	}	
	
	if(mistControlInfo.GetLampBlink()==BLINK_BASE){				//점등식
		m_btnBaseBlink.ChangeToAlterCondition();
		m_btnTotalBlink.ChangeToStandardCondition();
		m_btnSeqBlink.ChangeToStandardCondition();
	}else if(mistControlInfo.GetLampBlink()==BLINK_TOTAL){		//전체점멸
		m_btnBaseBlink.ChangeToStandardCondition();
		m_btnTotalBlink.ChangeToAlterCondition();
		m_btnSeqBlink.ChangeToStandardCondition();
	}else if(mistControlInfo.GetLampBlink()==BLINK_SEQ){			//순차점멸
		m_btnBaseBlink.ChangeToStandardCondition();
		m_btnTotalBlink.ChangeToStandardCondition();
		m_btnSeqBlink.ChangeToAlterCondition();
	}

	if(bIsDateChange){
		m_plot.ClearPlot();
		m_listControlRecvData.ClearAllRecord();
	}

	m_plot.AddPointByTimeAndMeter(mistControlInfo.GetHour(), mistControlInfo.GetMinute(), mistControlInfo.GetVisibleDistance1());
	m_plot.SetCriticalLineByMeter(mistControlInfo.GetCritialDistance());		//그래프 Update

	m_listControlRecvData.AddRecord(mistControlInfo);	//List Control Update

	//m_btnSetup.ChangeToSetupCondition();					//설정 버튼을 원상태로 초기화
	m_stcConnectImage.ChangeToConnect();

	//수신 체크 타이머를 다시 돌린다.
	if(CurrentInitFileInfo::Get().IsEthernet()){
		KillTimer(ID_RECV_EXPIRED);
		SetTimer(ID_RECV_EXPIRED,TIMER_TERM,NULL);
	}

	Invalidate();
}

void CMistControl2View::OnUpdateErrorMsg(const CString& strErrMsg)
{
	m_listControlRecvData.AddErrorRecord(strErrMsg);
	m_btnSetup.ChangeToErrorCondition();
}

/**
	mistControlInfos 배열에 저장된 값을 리스트 및 그래프에 저장한다.
*/
void CMistControl2View::OnUpdateTodaySaveData(const std::vector<MistControlInfo>& mistControlInfos)
{
	for(auto Iter=mistControlInfos.begin();Iter!=mistControlInfos.end(); ++Iter){
		if(Iter->IsError()){
			m_listControlRecvData.AddErrorRecord(Iter->GetErrorMsg());	//List Control Update
		}else{
			m_plot.AddPointByTimeAndMeter(Iter->GetHour(), Iter->GetMinute(), Iter->GetVisibleDistance1());
			m_plot.SetCriticalLineByMeter(Iter->GetCritialDistance());		//그래프 Update

			m_listControlRecvData.AddRecord(*Iter);	//List Control Update
		}
	}
}

void CMistControl2View::OnUpdateSendTimerSecond(int nSecond)
{
	m_editSendTimer.SetWindowText(IntToString(nSecond));
}

void CMistControl2View::OnUpdateSendStatus(CSetupButton::ButtonCondition buttonCondition)
{
	switch(buttonCondition)
	{
	case CSetupButton::SETUP:
		m_btnSetup.ChangeToSetupCondition();
		break;
	case CSetupButton::TRANSMIT:
		m_btnSetup.ChangeToTransmitCondition();
		break;
	case CSetupButton::ERROR_TO_TRANSMIT:
		m_btnSetup.ChangeToErrorCondition();
		break;
	default:
		break;
	}
}

void CMistControl2View::OnConnectSuccess(bool bSuccess)
{
	if(!bSuccess){
		AfxMessageBox(_T("서버 연결에 실패하였습니다! 연결상태를 확인해주세요"));
		m_stcConnectImage.ChangeToDisConnect();
	}else{
		m_stcConnectImage.ChangeToConnect();
		//SetTimer(ID_RECV_EXPIRED,TIMER_TERM,NULL);		//수신체크 타이머를 돌린다.
	}
}

void CMistControl2View::OnShowSendTimer(bool bShow)
{
	if(bShow){
		m_editSendTimer.ShowWindow(SW_SHOW);
		m_editSendTimer.SetWindowText(_T(""));
	}else{
		m_editSendTimer.ShowWindow(SW_HIDE);
		m_editSendTimer.SetWindowText(_T(""));
	}
}

void CMistControl2View::OnClose()
{
	AfxMessageBox(_T("서버와 연결이 끊어졌습니다!"));
	m_stcConnectImage.ChangeToDisConnect();
}

void CMistControl2View::OnTimerButtonExpired()
{
	m_pModel->RequestMistControlInfo();
}

/************************************************************************/
/*               이벤트 핸들러                                                        */
/************************************************************************/
/**
	설정버튼을 누르면 호출되는 함수.
*/
void CMistControl2View::OnBnClickedButtonSetup()
{	
	UpdateData(TRUE);
	m_pModel->SetControlModeAndLampBright(!m_btnControlMode.IsManual(),_ttoi(m_strEditBright));
}

/**
	임계거리 설정
*/
void CMistControl2View::OnBnClickedButtonSendCriticalDistance()
{
	CString strSendCriticalDistance;
	m_editSendCriticalDistance.GetWindowText(strSendCriticalDistance);
	m_pModel->SetCriticalDistance(_ttoi(strSendCriticalDistance));
}

/**
	밝기 증가 버튼 클릭
*/
void CMistControl2View::OnBnClickedButtonBrightUp()
{
	CString strBrightness;
	m_editBright.GetWindowText(strBrightness);
	m_nBrightness = _ttoi(strBrightness);
	if(m_nBrightness>=BRIGHT_MAX)
		return;

	m_nBrightness++;
	m_editBright.SetWindowText(IntToString(m_nBrightness));
}

/**
	밝기 감소 버튼 클릭
*/
void CMistControl2View::OnBnClickedButtonBrightDown()
{
	CString strBrightness;
	m_editBright.GetWindowText(strBrightness);
	m_nBrightness = _ttoi(strBrightness);

	if(m_nBrightness<=BRIGHT_MIN)
		return;

	m_nBrightness--;
	m_editBright.SetWindowText(IntToString(m_nBrightness));
}

/**
	버튼밝기 에디트박스를 수정할 때 밝기를 0~9로 고정한다.
*/
void CMistControl2View::OnEnChangeEditBright()
{
	UpdateData(TRUE);

	if(_ttoi(m_strEditBright)>BRIGHT_MAX)
	{
		m_strEditBright = IntToString(BRIGHT_MAX);
	}
	
	if(_ttoi(m_strEditBright)<BRIGHT_MIN)
	{
		m_strEditBright = IntToString(BRIGHT_MIN);
	}
	UpdateData(FALSE);
}


/*
	전송받는 시간이 초과됬을 경우 연결을 끊는 표시를 하고 타이머를 종료한다.
*/
void CMistControl2View::OnTimer(UINT_PTR nIDEvent)
{
	if(nIDEvent==ID_RECV_EXPIRED){
		m_stcConnectImage.ChangeToDisConnect();
		KillTimer(ID_RECV_EXPIRED);
	}
}


void CMistControl2View::OnBnClickedBtnBaseBlink()
{
	m_btnBaseBlink.ChangeToAlterCondition();
	m_btnTotalBlink.ChangeToStandardCondition();
	m_btnSeqBlink.ChangeToStandardCondition();
	m_pModel->SetLampBlink(BLINK_BASE);
}


void CMistControl2View::OnBnClickedBtnTotalBlink()
{
	m_btnBaseBlink.ChangeToStandardCondition();
	m_btnTotalBlink.ChangeToAlterCondition();
	m_btnSeqBlink.ChangeToStandardCondition();
	m_pModel->SetLampBlink(BLINK_TOTAL);
}


void CMistControl2View::OnBnClickedBtnSeqBlink()
{
	m_btnBaseBlink.ChangeToStandardCondition();
	m_btnTotalBlink.ChangeToStandardCondition();
	m_btnSeqBlink.ChangeToAlterCondition();
	m_pModel->SetLampBlink(BLINK_SEQ);
}


/**
	메뉴의 "이더넷 설정"을 누르면 호출되는 함수.
*/
void CMistControl2View::OnEthernetSetup()
{
	ConnectInfo connectInfo = CurrentInitFileInfo::Get().GetConnectInfo();
	CDlgEthernetSetup dlg(connectInfo.GetIP(),connectInfo.GetPort());
	if(dlg.DoModal()==IDOK){
		IniFileInfo iniFileInfo = CurrentInitFileInfo::Get();
		connectInfo.SetIP(dlg.m_strIP);
		connectInfo.SetPort(dlg.m_nPort);
		CurrentInitFileInfo::Get().SetConnectInfo(connectInfo);
		CIniFileManager::Write(iniFileInfo);

		m_pModel->Connect(connectInfo);
	}
}

void CMistControl2View::OnCDMASetup()
{
	CDlgCdmaSetup dlg;
	if(dlg.DoModal()==IDOK){
		m_pModel->Connect(CurrentInitFileInfo::Get().GetConnectInfo());
	}
}

void CMistControl2View::OnBnClickedButtonRecvCycleStart()
{
	CString strRecvCycle;
	m_editRecvCycle.GetWindowText(strRecvCycle);
	int nRecvCycleMinute = _ttoi(strRecvCycle);
	if(nRecvCycleMinute<=0){
		nRecvCycleMinute = 1;
	}
	m_editRecvCycle.SetWindowText(IntToString(nRecvCycleMinute));
	m_btnRecvCycleStart.StartTimer(nRecvCycleMinute);
	m_pModel->RequestMistControlInfo();
}


void CMistControl2View::OnBnClickedButtonRecvCycleStop()
{
	m_btnRecvCycleStart.StopTimer();
}


void CMistControl2View::OnBnClickedButtonRecvCurrent()
{
	m_pModel->RequestMistControlInfo();
}

//수신주기 Spin 컨트롤 입력시
void CMistControl2View::OnDeltaposSpinRecvCycle(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	
	CString strRecvCycle;
	m_editRecvCycle.GetWindowText(strRecvCycle);
	int nRecvCycle = _ttoi(strRecvCycle);
	if(pNMUpDown->iDelta < 0){	//위버튼 눌렀을시
		if(nRecvCycle>=9999){
			nRecvCycle=9999;	
		}else{
			nRecvCycle++;
		}
	}else{								//아래버튼 눌렀을시
		if(nRecvCycle<=0){
			nRecvCycle=0;	
		}else{
			nRecvCycle--;
		}
	}
	m_editRecvCycle.SetWindowText(IntToString(nRecvCycle));

	*pResult = 0;
}
