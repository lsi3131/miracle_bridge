
// TestDoubleBufferView.cpp : CTestDoubleBufferView 클래스의 구현
//

#include "stdafx.h"
// SHARED_HANDLERS는 미리 보기, 축소판 그림 및 검색 필터 처리기를 구현하는 ATL 프로젝트에서 정의할 수 있으며
// 해당 프로젝트와 문서 코드를 공유하도록 해 줍니다.
#ifndef SHARED_HANDLERS
#include "TestDoubleBuffer.h"
#endif

#include "TestDoubleBufferDoc.h"
#include "TestDoubleBufferView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTestDoubleBufferView

IMPLEMENT_DYNCREATE(CTestDoubleBufferView, CView)

BEGIN_MESSAGE_MAP(CTestDoubleBufferView, CView)
	// 표준 인쇄 명령입니다.
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CTestDoubleBufferView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_WM_CREATE()
	ON_BN_CLICKED(IDC_BTN_TEST, OnClickTestBtn)
END_MESSAGE_MAP()

// CTestDoubleBufferView 생성/소멸

CTestDoubleBufferView::CTestDoubleBufferView()
{
	

}

CTestDoubleBufferView::~CTestDoubleBufferView()
{
}

int CTestDoubleBufferView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	m_btnTest.Create(_T("버튼입니다!"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,CRect(10,10,80,40),this,IDC_BTN_TEST);

	return 0;
}

BOOL CTestDoubleBufferView::PreCreateWindow(CREATESTRUCT& cs)
{
	return CView::PreCreateWindow(cs);
}

// CTestDoubleBufferView 그리기

void CTestDoubleBufferView::OnDraw(CDC* /*pDC*/)
{
	CTestDoubleBufferDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

}

// CTestDoubleBufferView 인쇄
void CTestDoubleBufferView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CTestDoubleBufferView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 기본적인 준비
	return DoPreparePrinting(pInfo);
}

void CTestDoubleBufferView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 인쇄하기 전에 추가 초기화 작업을 추가합니다.
}

void CTestDoubleBufferView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 인쇄 후 정리 작업을 추가합니다.
}

void CTestDoubleBufferView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CTestDoubleBufferView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}

void CTestDoubleBufferView::OnClickTestBtn()
{
	TRACE(_T("Click Btn!\n"));
}

// CTestDoubleBufferView 진단

#ifdef _DEBUG
void CTestDoubleBufferView::AssertValid() const
{
	CView::AssertValid();
}

void CTestDoubleBufferView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CTestDoubleBufferDoc* CTestDoubleBufferView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTestDoubleBufferDoc)));
	return (CTestDoubleBufferDoc*)m_pDocument;
}
#endif //_DEBUG




// CTestDoubleBufferView 메시지 처리기



