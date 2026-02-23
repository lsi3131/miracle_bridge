
// TestDumiServerDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "TestDumiServer.h"
#include "TestDumiServerDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CTestDumiServerDlg 대화 상자

CTestDumiServerDlg::CTestDumiServerDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CTestDumiServerDlg::IDD, pParent),
	m_bServerStart(false),
	m_server(this)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_strEditIP = _T("");
	m_strEditPort = _T("");
	m_strEditRecv = _T("");
	m_strEditSend = _T("");
}

void CTestDumiServerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_IP, m_strEditIP);
	//  DDX_Control(pDX, IDC_EDIT_PORT, m_strEditPort);
	DDX_Text(pDX, IDC_EDIT_PORT, m_strEditPort);
	DDX_Text(pDX, IDC_EDIT_RECV, m_strEditRecv);
	DDX_Text(pDX, IDC_EDIT_SEND_MESSAGE, m_strEditSend);
}

BEGIN_MESSAGE_MAP(CTestDumiServerDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_RECV_SOCKET_DATA(OnRecvData)
	ON_BN_CLICKED(IDC_BUTTON_SERVER_START, &CTestDumiServerDlg::OnBnClickedButtonServerStart)
	ON_BN_CLICKED(IDC_BUTTON_SERVER_STOP, &CTestDumiServerDlg::OnBnClickedButtonServerStop)
	ON_BN_CLICKED(IDC_BUTTON_SEND_MESSAGE, &CTestDumiServerDlg::OnBnClickedButtonSendMessage)
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CTestDumiServerDlg::OnBnClickedButtonClose)
END_MESSAGE_MAP()


LRESULT CTestDumiServerDlg::OnRecvData(TCHAR* pRecvData,int nLength)
{
	return 0;
}

// CTestDumiServerDlg 메시지 처리기

BOOL CTestDumiServerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	m_strEditPort=_T("4000");
	UpdateData(false);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CTestDumiServerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CTestDumiServerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CTestDumiServerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CTestDumiServerDlg::OnBnClickedButtonServerStart()
{
	UpdateData(true);
	if(!m_bServerStart){
		UINT nPort = _ttoi(m_strEditPort);
		if(m_server.Create(nPort)==false){
			TRACE(_T("Create Fail!\n"));
			m_bServerStart=false;
			return;
		}

		AfxMessageBox(_T("Server Start!"));
		m_server.Listen();
		m_bServerStart=true;
	}
}


void CTestDumiServerDlg::OnBnClickedButtonServerStop()
{
	
}


void CTestDumiServerDlg::OnBnClickedButtonSendMessage()
{
	
}


void CTestDumiServerDlg::OnBnClickedButtonClose()
{
	
}

void CTestDumiServerDlg::OnReceiveData(BYTE *pReceiveData, int nLength)
{
#ifdef _UNICODE
	CString strRecvData = ConvertMultibyteToUnicode((char *)pReceiveData);
#else
	CString strRecvData((const CHAR*)pReceiveData);
#endif
	TRACE(_T("%s\n"), strRecvData);
	TRACE(_T("Receive Somthing!\n"));	
}