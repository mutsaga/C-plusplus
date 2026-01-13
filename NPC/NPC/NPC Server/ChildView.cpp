
// ChildView.cpp : CChildView 클래스의 구현
//

#include "stdafx.h"
#include "NPC Server.h"
#include "ChildView.h"
#include "ServerSocket.h"
#include "TGameRoom.h"
#include "User.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CChildView

CChildView::CChildView()
{
	FiniteStateMachine*  fsm;
	int i ;

	for( i = 0 ; i < 7 ; i++ )
	{
		fsm = new FiniteStateMachine() ;

		fsm->addStateTransition( Character::STATE_STAND, Character::EVENT_FINDTARGET, Character::STATE_ATTACK );
		fsm->addStateTransition( Character::STATE_STAND, Character::EVENT_BEATTACKED, Character::STATE_ATTACK );
		fsm->addStateTransition( Character::STATE_STAND, Character::EVENT_PATROL, Character::STATE_MOVE );

		fsm->addStateTransition( Character::STATE_MOVE, Character::EVENT_FINDTARGET, Character::STATE_ATTACK );
		fsm->addStateTransition( Character::STATE_MOVE, Character::EVENT_STOPWALK, Character::STATE_STAND );

		fsm->addStateTransition( Character::STATE_ATTACK, Character::EVENT_LOSTTARGET, Character::STATE_STAND );
		fsm->addStateTransition( Character::STATE_ATTACK, Character::EVENT_HEALTHDRYUP, Character::STATE_RUNAWAY );

		fsm->addStateTransition( Character::STATE_RUNAWAY, Character::EVENT_LOSTTARGET, Character::STATE_STAND );

		fsm->setCurrentState( Character::STATE_MOVE );


		Character* enemy = new Character( fsm, 10 + rand() % 10, 2 + rand() % 3 );

		enemy->setPosition( rand() % 700, rand() % 500 );
		listEnemyCharacter.AddTail( enemy );
	}

	// NPC 위치 조정을 위한 임시 캐릭터
	m_TempCharacter = new Character( 0, 0, 0 );
	m_TempCharacter->setPosition( -1000, -1000 );


	IGameRoom.m_plistEnemyCharacter = &listEnemyCharacter;
	////TODO 이거 추가에요 확인하세요
}

CChildView::~CChildView()
{
	while( listEnemyCharacter.GetCount() > 0 )
		delete listEnemyCharacter.RemoveHead();

	delete m_TempCharacter;
}


BEGIN_MESSAGE_MAP(CChildView, CWnd)
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CChildView 메시지 처리기

BOOL CChildView::PreCreateWindow(CREATESTRUCT& cs) 
{
	if (!CWnd::PreCreateWindow(cs))
		return FALSE;

	cs.dwExStyle |= WS_EX_CLIENTEDGE;
	cs.style &= ~WS_BORDER;
	cs.lpszClass = AfxRegisterWndClass(CS_HREDRAW|CS_VREDRAW|CS_DBLCLKS, 
		::LoadCursor(NULL, IDC_ARROW), reinterpret_cast<HBRUSH>(COLOR_WINDOW+1), NULL);

	return TRUE;
}
// 캐릭터 화면 출력
void CChildView::OnPaint() 
{
	CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트
	
	POSITION pos01;	// 위치 값
	TList::Position pos02;
	Character* ch;	// 캐릭터
	CUser* ch01 ;
	CString str;		// 
	POINT ps ;
	CBrush NewBrush(RGB(0,0,0));

	char* message[] =		// NPC 상태 값
	{
		"Stand", "Move", "Attack", "RunAway", "PC"
	};

	// 적 캐릭터 화면에 출력
	pos01 = IGameRoom.m_plistEnemyCharacter->GetHeadPosition() ;
	while( pos01 != 0 )
	{
		ch = IGameRoom.m_plistEnemyCharacter->GetNext( pos01 );
		
		dc.Rectangle(	ch->getPosition().x - 5, ch->getPosition().y - 5,
						ch->getPosition().x + 5, ch->getPosition().y + 5 );

		RECT rect = {	ch->getPosition().x - ch->getRadius() * 7,
						ch->getPosition().y - ch->getRadius() * 7,
						ch->getPosition().x + ch->getRadius() * 7,
						ch->getPosition().y + ch->getRadius() * 7 };
		dc.DrawEdge( &rect, BDR_RAISEDOUTER, BF_RECT );	
		str = message[ch->getState()] ;
		dc.TextOut( ch->getPosition().x-20, ch->getPosition().y+5, str );
	}

	// 클라이언트 캐릭 화면 출력
	pos02 = IGameRoom.m_pLisCUser.HeadPosition() ;
	while( IGameRoom.m_pLisCUser.IsEnd( pos02 ) == false )
	{		
		ch01 = ( CUser* )IGameRoom.m_pLisCUser.GetItem( pos02++ ) ;
		
		dc.SelectObject(&NewBrush) ;
		dc.Rectangle( ch01->getPosition().x - 5, ch01->getPosition().y - 5,
					ch01->getPosition().x + 5, ch01->getPosition().y + 5 );
		str = message[4] ;
		dc.TextOut( ch01->getPosition().x-10, ch01->getPosition().y+5, str );
	}
}


void CChildView::updateScreen()
{
	Invalidate();
}

// 캐릭터 위치 이동 처리
void CChildView::processCharacter()
{
	POSITION pos;
	TList::Position pos02;
	Character *enemy, *temp ;
	CUser *user ;
	DWORD i = 0 ;

	temp = new Character( 0, 0, 0 );

	i = IGameRoom.m_pLisCUser.Size() ;

	if( i == 0 )
	{
		pos = listEnemyCharacter.GetHeadPosition();
		while( pos != 0 )
		{
			enemy = listEnemyCharacter.GetNext( pos );

			enemy->process( m_TempCharacter );
		}
	}
	else
	{
		pos = listEnemyCharacter.GetHeadPosition();
		while( pos != 0 )
		{
			enemy = listEnemyCharacter.GetNext( pos );	

			if( Character::STATE_ATTACK == enemy->getState() )
			{
				pos02 = IGameRoom.m_pLisCUser.HeadPosition();
				while( IGameRoom.m_pLisCUser.IsEnd( pos02 ) == false )
				{					
					user = ( CUser* )IGameRoom.m_pLisCUser.GetItem( pos02++ ) ;
					temp->setPosition( user->getPosition() );
					if( user->m_SerialNumber == enemy->m_AttackNumber )
					{
						enemy->process( temp );						
					}
				}		
			}
			else
			{
				pos02 = IGameRoom.m_pLisCUser.HeadPosition();
				while( IGameRoom.m_pLisCUser.IsEnd( pos02 ) == false )
				{
					user = ( CUser* )IGameRoom.m_pLisCUser.GetItem( pos02++ ) ;
					temp->setPosition( user->getPosition() );
					temp->m_AttackNumber = user->m_Socket;

					enemy->process( temp );
				}
			}
		}
		//pos = listEnemyCharacter.GetHeadPosition();
		//while( pos != 0 )
		//{
		//	enemy = listEnemyCharacter.GetNext( pos );
		//	pos02 = IGameRoom.m_pLisCUser.HeadPosition();
		//	while( IGameRoom.m_pLisCUser.IsEnd( pos02 ) == false )
		//	{
		//		user = ( CUser* )IGameRoom.m_pLisCUser.GetItem( pos02++ ) ;
		//		temp->setPosition( user->getPosition() );
		//		enemy->process( temp );
		//	}
		//}
	}
}

/*
// 입력 키 확인 후 처리
void CChildView::processKey()
{
	POINT pos = userCharacter->getPosition();

	if( GetAsyncKeyState( VK_LEFT  ) ) userCharacter->setPosition( pos.x - 2, pos.y     );
	if( GetAsyncKeyState( VK_UP    ) ) userCharatcer->setPosition( pos.x    , pos.y - 2 );
	if( GetAsyncKeyState( VK_RIGHT ) ) userCharacter->setPosition( pos.x + 2, pos.y     );
	if( GetAsyncKeyState( VK_DOWN  ) ) userCharacter->setPosition( pos.x    , pos.y + 2 );
}

// 마우스 클릭 시 위치 값 저장
void CChildView::onMouseMove( POINT pos )
{
	userCharacter->setPosition( pos );
} */

BOOL CChildView::PreTranslateMessage(MSG* pMsg) 
{
	//if( pMsg->message == WM_MOUSEMOVE )
	//{
	//	userCharatcer->setPosition( LOWORD( pMsg->lParam ), HIWORD( pMsg->lParam ) );
	//}

	return CWnd ::PreTranslateMessage(pMsg);
}
BOOL CChildView::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if( !ISessionSvr.Init() )			return 1;			// 섹션 / IOCP / 소켓 생성
    if( !ISessionSvr.SetSessionSvr() )	return 1;			// 대기 상태 (클라 접속 대비)
	
	return CWnd::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
}