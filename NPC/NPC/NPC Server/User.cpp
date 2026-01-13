#include "stdafx.h"
#include "TAccountMgr.h"
#include "TException.h"
#include "TSessionMgr.h"
#include "TGameRoom.h"
#include "User.h"
#include "NPC Server.h"
#include "MainFrm.h"
#include "TGameRoom.h"

TIMPLEMENT_DYNAMIC(CUser)
TIMPLEMENT_DYNCREATE(CUser)

CUser::CUser() : gameReady( false ) 
{
//	m_pFieldProxy = new TFieldProxy( this );	
	m_SerialNumber = this->m_Socket ;
}

CUser::~CUser()
{
//	delete m_pFieldProxy;
}
void CUser::SetSocket( SOCKET socket)
{
	TSession::SetSocket( socket );	
}
void CUser::SetSockAddr( struct sockaddr FAR* addr )
{
	TSession::SetSockAddr( addr );
}
void CUser::OnCreate()
{
	TSession::OnCreate();
//	SendMessage( GS_CONNECTIONSUCCESS_ACK );
}
void CUser::OnDestory()
{
	IGameRoom.DeleteCUser( this );
	TSession::OnDestroy();
}
void CUser::PacketParsing( TPacket& packet )
{
	try
	{		
		switch( packet.GetID() )
		{ 
		case  FSM_CONNECTIONSUCCESS_REQ :	ConnectionSuccessReq ( packet ) ; break ;
		case  FSM_NPCINFO_REQ :				onNpcInfoReq ( packet ) ;     break ;
		case  FSM_PCINFO_REQ :				onPcInfoReq ( packet ) ;     break ;
		case  FSM_NPCINFONEW_REQ :			onNpcInfoNewReq( packet ) ; break ;
		}
	}
	catch( TInvalidPacketException* ex )
	{
		delete ex;
	}
}

void CUser::ConnectionSuccessReq( TPacket& packet )
{
	long x, y ;
	packet >> x >> y ; 	
	TPacket sendPacket( FSM_CONNECTIONSUCCESS_ACK ) ;

	characterPos.x = x ;
	characterPos.y = y ;	

	if( IGameRoom.AddCUser( this ) == false )
		throw ( new TSessionAbortException());
	
	SendMessage( sendPacket ) ;
}

void CUser::onNpcInfoReq ( TPacket& packet )
{	
	TPacket sendPacket ;								//요청 자료 패킷	
	Character* ch ;										//임시 캐릭터 정보
	POSITION pos ;										//리스트 위치값
	POINT ps ;	//임시 캐릭터 위치값	
	

	sendPacket.SetID( FSM_NPCINFO_ACK );	
	//if(!m_pRoom) afxMessagebox(_T("CUser::onNpcInfoReq m_pRoom포인터값이 비었음"));
	pos = m_pRoom->m_plistEnemyCharacter->GetHeadPosition() ;
		
	while( pos != 0 )
	{	
		ch = m_pRoom->m_plistEnemyCharacter->GetNext( pos );
		ps = ch->getPosition() ;
		sendPacket << ps.x << ps.y << ch->getRadius() << ch->getSpeed() << ch->getState() ;		
	}
	SendMessage( sendPacket ) ;
}

void CUser::onPcInfoReq( TPacket& packet)
{
	TPacket sendPacket ;							//요청 자료 패킷
	CUser* ch ;										//임시 캐릭터 정보
	TList::Position pos ;							//리스트 위치값
	POINT ps ;					
	//int count = 0 ;
	
	sendPacket.SetID( FSM_PCINFO_ACK );

	sendPacket << IGameRoom.m_pLisCUser.Size()-1 ;
	pos = IGameRoom.m_pLisCUser.HeadPosition() ;
	
	while( IGameRoom.m_pLisCUser.IsEnd( pos ) == false )
	{		
		ch = ( CUser* )IGameRoom.m_pLisCUser.GetItem( pos++ ) ;
		if( ch == this ) continue;
		ps = ch->getPosition();
		sendPacket << ps.x << ps.y ;
	}
	SendMessage( sendPacket );	
}

void CUser::onNpcInfoNewReq( TPacket& packet )
{
	TPacket sendPacket ;	
	long x, y ;	
	Character* ch ;										//임시 캐릭터 정보
	POSITION pos ;										//리스트 위치값
	POINT ps ;	//임시 캐릭터 위치값	
	
	packet >> x >> y ; 									
	characterPos.x = x ;
	characterPos.y = y ;
	
	sendPacket.SetID( FSM_NPCINFO_ACK );
	//if(!m_pRoom) afxMessagebox(_T("CUser::onNpcInfoReq m_pRoom포인터값이 비었음"));
	pos = m_pRoom->m_plistEnemyCharacter->GetHeadPosition() ;
		
	while( pos != 0 )
	{	
		ch = m_pRoom->m_plistEnemyCharacter->GetNext( pos );
		ps = ch->getPosition() ;
		sendPacket << ps.x << ps.y << ch->getRadius() << ch->getSpeed() << ch->getState() ;		
	}
	SendMessage( sendPacket ) ;
}

/*
//계정 정보 패킷
void CUser::OnSCVerifyAccountReq( TPacket& packet )
{
	TPacket sendPacket;
	TString account, password;
	int result;

	packet >> account >> password;

	result = ( int )IAccountMgr.VerifyAccount( account, password );

	sendPacket.SetID( SC_VERIFYACCOUNT_ACK ) << result;
	SendMessage( sendPacket );

	if( result != VR_Success )
		throw ( new TSessionAbortException( TString( _T( "Invalid account" ) ) ) );
}

// 채팅
void CUser::OnSCChatMsgReq( TPacket& packet )
{
	packet.SetID( FS_CHATMSG_REQ );
	m_pFieldProxy->SendMessage( packet );
}

// 방 로비
void CUser::onGGEnterGameRoomReq( TPacket& packet )
{
	TPacket sendPacket( GG_ENTERGAMEROOM_ACK );

	packet >> account;

	if( IGameRoom.IsStarted() == true ||
		IGameRoom.Enter( this ) == false )
		throw ( new TSessionAbortException() );
}

// 유저 목록
void CUser::onGGCUserListReq( TPacket& packet )
{
	IGameRoom.SendCUserList( this );
}

// 채팅 중계
void CUser::onGGChatMessageReq( TPacket& packet )
{
	TPacket sendPacket( GG_CHATMESSAGE_ACK );
	TString message;

	packet >> message;
	sendPacket << account << message;

	IGameRoom.Broadcast( sendPacket, 0, true );
}

// 게임 준비
void CUser::onGGReadyReq( TPacket& packet )
{
	TPacket sendPacket( GG_READY_ACK );

	packet >> gameReady;

	sendPacket << GetAccount() << gameReady;
	IGameRoom.Broadcast( sendPacket, 0, true );
}

// 게임 시작
void CUser::onGGStartGameReq( TPacket& packet )
{
	TPacket sendPacket( GG_STARTGAME_ACK );

	if( IGameRoom.StartGame() == false )
	{
		sendPacket << ( bool )false;
		SendMessage( sendPacket );
	}
	else
	{
		sendPacket << ( bool )true << ( int )1234;
		IGameRoom.Broadcast( sendPacket );
	}
}

// 
void CUser::onGGNewBlockReq( TPacket& packet )
{
	TPacket sendPacket( GG_NEWBLOCK_ACK );
	int block;

	packet >> block;
	sendPacket << GetAccount() << block;

	IGameRoom.Broadcast( sendPacket, this );
}

void CUser::onGGMoveBlockReq( TPacket& packet )
{
	TPacket sendPacket( GG_MOVEBLOCK_ACK );
	int x, y, dir;

	packet >> x >> y >> dir;
	sendPacket << GetAccount() << x << y << dir;

	IGameRoom.Broadcast( sendPacket, this, true );
}

void CUser::onGGFixBlockReq( TPacket& packet )
{
	TPacket sendPacket( GG_FIXBLOCK_ACK );
	int x, y, dir;

	packet >> x >> y >> dir;
	sendPacket << GetAccount() << x << y << dir;

	IGameRoom.Broadcast( sendPacket, this, true );
}


// 게임 종료
void CUser::onGGGameOverReq( TPacket& packet )
{
	TPacket sendPacket( GG_GAMEOVER_ACK );

	sendPacket << account;
	IGameRoom.Broadcast( sendPacket );
}*/