
// MainFrm.cpp : CMainFrame 클래스의 구현
//

#include "stdafx.h"
#include "NPC Client.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMainFrame

IMPLEMENT_DYNAMIC(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_WM_SETFOCUS()
	ON_WM_TIMER()
END_MESSAGE_MAP()

// CMainFrame 생성/소멸

CMainFrame::CMainFrame()
{
	// TODO: 여기에 멤버 초기화 코드를 추가합니다.
}

CMainFrame::~CMainFrame()
{
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// 프레임의 클라이언트 영역을 차지하는 뷰를 만듭니다.
	if (!m_wndView.Create(NULL, NULL, AFX_WS_DEFAULT_VIEW,
		CRect(0, 0, 0, 0), this, AFX_IDW_PANE_FIRST, NULL))
	{
		TRACE0("뷰 창을 만들지 못했습니다.\n");
		return -1;
	}

	IClientSocket->create( m_hWnd, receivePacket, this ) ;
	IClientSocket->connectTo( "127.0.0.1", 9990 ) ;
	m_wndView.parseMessage() ;


//	m_ClientSocket.create( m_hWnd, receivePacket, this );
//	m_ClientSocket.connectTo("127.0.0.1", 9990);


	SetTimer( 0, 100, 0 ) ;
	SetTimer( 1, 20, 0 ) ;
	SetTimer( 2, 50, 0 ) ;

	srand( time( 0 ) ) ;

	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	cs.style = WS_OVERLAPPED | WS_CAPTION | FWS_ADDTOTITLE
		 | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;

	cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
	cs.lpszClass = AfxRegisterWndClass(0);
	return TRUE;
}

// CMainFrame 진단

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}
#endif //_DEBUG


// CMainFrame 메시지 처리기

void CMainFrame::OnSetFocus(CWnd* /*pOldWnd*/)
{
	// 뷰 창으로 포커스를 이동합니다.
	m_wndView.SetFocus();
}

BOOL CMainFrame::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo)
{
	// 뷰에서 첫째 크랙이 해당 명령에 나타나도록 합니다.
	if (m_wndView.OnCmdMsg(nID, nCode, pExtra, pHandlerInfo))
		return TRUE;

	// 그렇지 않으면 기본 처리합니다.
	return CFrameWnd::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

void CMainFrame::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	//if( nIDEvent == 0 )
	//	m_wndView.parseMessage() ;
	if( nIDEvent == 1 )
		m_wndView.processKey() ;
	if( nIDEvent == 2 )
		m_wndView.updateScreen()  ;	

	IClientSocket->selectEvent() ;
//	m_ClientSocket.selectEvent();

	CFrameWnd::OnTimer(nIDEvent);
}

//LRESULT CMainFrame::OnClientSocketConnect( WPARAM wParam, LPARAM lParam )
//{
//	gameScreen->onSocketConnect( wParam, lParam );
//	return 0;
//}
//
//LRESULT CMainFrame::OnClientSocketClose( WPARAM wParam, LPARAM lParam )
//{
//	gameScreen->onSocketClose( wParam, lParam );
//	return 0;
//}

void CMainFrame::receivePacket( TPacket& packet, TClientSocket* parent, void* arg )
{
	CMainFrame* frame = ( CMainFrame* )arg;

	frame->m_wndView.PacketParsing( packet );
}