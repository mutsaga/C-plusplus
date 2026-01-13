// ChildView.cpp : CChildView 클래스의 구현

#include "stdafx.h"
#include "NPC Client.h"
#include "ChildView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CChildView

CChildView::CChildView()
{	
//  Create my character 나의 캐릭터 생성
	m_pMyCharacter = new Character( 0, 0, 0 );
	m_pMyCharacter->setPosition( 400, 300 );		
}

CChildView::~CChildView()
{
	while( listEnemyCharacters.GetCount() > 0 )
		delete listEnemyCharacters.RemoveHead();

	while( listPlayerCharacters.GetCount() > 0 )
		delete listPlayerCharacters.RemoveHead();

	delete m_pMyCharacter ;	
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

void CChildView::OnPaint() 
{
	CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트
	
	POSITION pos;			// 위치 값
	Character* ch;			// 캐릭터
	CString str;			// 임시 문자값
	CBrush NewBrush(RGB(0,0,0));
	char* message[] =		// NPC 상태 값
	{
		"Stand", "Move", "Attack", "RunAway", "PC"
	};

	pos = listEnemyCharacters.GetHeadPosition();

	while( pos != 0 )
	{
		ch = listEnemyCharacters.GetNext( pos );

		dc.Rectangle( ch->getPosition().x - 5, ch->getPosition().y - 5,
					ch->getPosition().x + 5, ch->getPosition().y + 5 );

		RECT rect = { ch->getPosition().x - ch->getRadius() * 7,
						ch->getPosition().y - ch->getRadius() * 7,
						ch->getPosition().x + ch->getRadius() * 7,
						ch->getPosition().y + ch->getRadius() * 7 };
		dc.DrawEdge( &rect, BDR_RAISEDOUTER, BF_RECT );
		str = message[ch->m_dwState] ;
		dc.TextOut( ch->getPosition().x-20, ch->getPosition().y+10, str );
	}

	pos = listPlayerCharacters.GetHeadPosition() ;

	while( pos != 0 )
	{
		ch = listPlayerCharacters.GetNext( pos ) ;

		dc.SelectObject(&NewBrush) ;
		dc.Rectangle( ch->getPosition().x - 5, ch->getPosition().y - 5,
					ch->getPosition().x + 5, ch->getPosition().y + 5 );
		str = message[4] ;		
		dc.TextOut( ch->getPosition().x-10, ch->getPosition().y+5, str );

	}

	dc.SelectObject(&NewBrush) ;
	dc.Rectangle( m_pMyCharacter->getPosition().x - 5, m_pMyCharacter->getPosition().y - 5,
				m_pMyCharacter->getPosition().x + 5, m_pMyCharacter->getPosition().y + 5 );
	str = message[4] ;	
	dc.TextOut( m_pMyCharacter->getPosition().x-10, m_pMyCharacter->getPosition().y+5, str );
}


void CChildView::updateScreen()
{
	Invalidate();
}

// 내 캐릭터 위치 이동 처리
//void CChildView::processCharacter()
//{
//	POSITION pos;
//	Character* ch;
//
//	pos = listCharacter.GetHeadPosition();
//	while( pos != 0 )
//	{
//		ch = listCharacter.GetNext( pos );
//
//		ch->process( myCharacter );
//	}
//}

// 입력 키 확인 후 처리
void CChildView::processKey()
{
	POINT pos = m_pMyCharacter->getPosition();

	if( GetAsyncKeyState( VK_LEFT  ) ) m_pMyCharacter->setPosition( pos.x - 2, pos.y     );
	if( GetAsyncKeyState( VK_UP    ) ) m_pMyCharacter->setPosition( pos.x    , pos.y - 2 );
	if( GetAsyncKeyState( VK_RIGHT ) ) m_pMyCharacter->setPosition( pos.x + 2, pos.y     );
	if( GetAsyncKeyState( VK_DOWN  ) ) m_pMyCharacter->setPosition( pos.x    , pos.y + 2 );
}

// 마우스 클릭 시 위치 값 저장
void CChildView::onMouseMove( POINT pos )
{
	m_pMyCharacter->setPosition( pos );
}

BOOL CChildView::PreTranslateMessage(MSG* pMsg) 
{
	if( pMsg->message == WM_MOUSEMOVE )
	{
		m_pMyCharacter->setPosition( LOWORD( pMsg->lParam ), HIWORD( pMsg->lParam ) );
	}

	return CWnd ::PreTranslateMessage(pMsg);
}

void CChildView::PacketParsing( TPacket& packet )
{
	try
	{		
		switch( packet.GetID() )
		{
		case  FSM_CONNECTIONSUCCESS_ACK :	ConnectionSuccessAck ( packet ) ; break ;
		case  FSM_NPCINFO_ACK :				onNpcInfoAck ( packet );	break;
		case  FSM_PCINFO_ACK :				onPcInfoAck ( packet );     break;
		}
	}
	catch( TInvalidPacketException* ex )
	{
		delete ex;
	}
}

// 통신 시작을 위한 클라이언트의 시작 패킷  1회만 전송
void CChildView::parseMessage()
{
	TPacket sendPacket( FSM_CONNECTIONSUCCESS_REQ );
	sendPacket << m_pMyCharacter->position.x << m_pMyCharacter->position.y ;	
	IClientSocket->sendPacket( sendPacket ) ;
}

void CChildView::ConnectionSuccessAck ( TPacket& packet )
{
	TPacket sendPacket( FSM_NPCINFO_REQ );	
	IClientSocket->sendPacket( sendPacket ) ;
}

void CChildView::onNpcInfoAck ( TPacket& packet )
{
	if ( 0 == listEnemyCharacters.GetCount() )
	{
		for( int i = 0 ; i < 7 ; i++ )
		{
			FiniteStateMachine*  fsm;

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

			Character* enemy = new Character( fsm, 0, 0 );

			LONG x, y ;
			int r, s ;
			DWORD c ;
			//TODO 이거 추가에요 확인하세요 -> 넣은 형태의 값을 그대로 뽑아야 해요!! 절대 주의!!
			//LONG으로 넣었으면 LONG으로 빼야 하고 DOWRD로 넣었으면 DWORD로 빼야 해요 정확하게 데이터 크기로 빼기 때문에 
			//1byte 하나에 지옥을 맛볼정도로 개고생 안하려면 절대 주의!!!!!!!!!!!!!

			packet >> x >> y >> r >> s >> c ;
			enemy->position.x	= x ;
			enemy->position.y	= y ;
			enemy->radius		= r ;
			enemy->speed		= s ;
			enemy->m_dwState	= c ;

			listEnemyCharacters.AddTail( enemy );					
		}

		TPacket sendPacket( FSM_PCINFO_REQ );
		IClientSocket->sendPacket( sendPacket ) ;
	}
	else
	{
		listEnemyCharacters.RemoveAll();
		for( int i = 0 ; i < 7 ; i++ )
		{
			FiniteStateMachine*  fsm;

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

			Character* enemy = new Character( fsm, 0, 0 );

			LONG x, y;
			int r, s;
			DWORD c;

			packet >> x >> y >> r >> s >> c ;
			enemy->position.x	= x ;
			enemy->position.y	= y ;
			enemy->radius		= r ;
			enemy->speed		= s ;
			enemy->m_dwState	= c ;

			listEnemyCharacters.AddTail( enemy );			
		}
		TPacket sendPacket( FSM_PCINFO_REQ );
		IClientSocket->sendPacket( sendPacket ) ;
	}	
}

void CChildView::onPcInfoAck( TPacket& packet )
{
	int count ;

	packet >> count ;

	if( 0 == listPlayerCharacters.GetCount() )
	{
		for( int i=0 ; i < count ; i++ )
		{
			Character* player = new Character( 0, 0, 0 );

			LONG x, y ;
			packet >> x >> y ;
			player->position.x  = x ;
			player->position.y  = y ;			
			
			listPlayerCharacters.AddTail( player );			
		}
		TPacket sendPacket( FSM_NPCINFONEW_REQ );
		sendPacket << m_pMyCharacter->position.x << m_pMyCharacter->position.y ;
		IClientSocket->sendPacket( sendPacket ) ;
	}
	else
	{
		listPlayerCharacters.RemoveAll();
		for( int i=0 ; i < count ; i++ )
		{
			Character* player = new Character( 0, 0, 0 );

			LONG x, y ;
			packet >> x >> y ;
			player->position.x  = x ;
			player->position.y  = y ;
						
			listPlayerCharacters.AddTail( player );			
		}	
		TPacket sendPacket( FSM_NPCINFONEW_REQ );
		sendPacket << m_pMyCharacter->position.x << m_pMyCharacter->position.y ;
		IClientSocket->sendPacket( sendPacket ) ;
	}
	
}