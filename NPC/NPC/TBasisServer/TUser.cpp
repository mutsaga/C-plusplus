#include "TUser.h"
#include "TAccountMgr.h"
#include "TProtocol.h"
#include "TAccountMgr.h"
#include "TGameRoom.h"
#include "TException.h"
#include "TSessionMgr.h"

TIMPLEMENT_DYNAMIC(TUser)
TIMPLEMENT_DYNCREATE(TUser)

TUser::TUser() : gameReady( false ) 
{
	m_pFieldProxy = new TFieldProxy( this );	
}

TUser::~TUser()
{
	delete m_pFieldProxy;
}
void TUser::SetSocket( SOCKET socket)
{
	TSession::SetSocket( socket );
}
void TUser::SetSockAddr( struct sockaddr FAR* addr )
{
	TSession::SetSockAddr( addr );
}
void TUser::OnCreate()
{
	TSession::OnCreate();
	SendMessage( GS_CONNECTIONSUCCESS_ACK );
}
void TUser::OnDestory()
{
	IGameRoom.Leave( this );
	TSession::OnDestroy();
}
void TUser::PacketParsing( TPacket& packet )
{
	try
	{
		switch( packet.GetID() )
		{
		case  SC_VERIFYACCOUNT_REQ :	OnSCVerifyAccountReq( packet );		break;
		case  SC_CHATMSG_REQ :			OnSCChatMsgReq( packet );			break;
		case  GG_ENTERGAMEROOM_REQ :	onGGEnterGameRoomReq( packet );		break;
		case  GG_USERLIST_REQ :			onGGUserListReq( packet );			break;
		case  GG_CHATMESSAGE_REQ :		onGGChatMessageReq( packet );		break;

		case  GG_READY_REQ :			onGGReadyReq( packet );				break;
		case  GG_STARTGAME_REQ :		onGGStartGameReq( packet );			break;
		case  GG_NEWBLOCK_REQ :			onGGNewBlockReq( packet );			break;
		case  GG_MOVEBLOCK_REQ :		onGGMoveBlockReq( packet );			break;
		case  GG_FIXBLOCK_REQ :			onGGFixBlockReq( packet );			break;
		case  GG_GAMEOVER_REQ :			onGGGameOverReq( packet );			break;
		}
	}
	catch( TInvalidPacketException* ex )
	{
		delete ex;
	}
}

void TUser::OnSCVerifyAccountReq( TPacket& packet )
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
void TUser::OnSCChatMsgReq( TPacket& packet )
{
	packet.SetID( FS_CHATMSG_REQ );
	m_pFieldProxy->SendMessage( packet );
}

// 방 로비
void TUser::onGGEnterGameRoomReq( TPacket& packet )
{
	TPacket sendPacket( GG_ENTERGAMEROOM_ACK );

	packet >> account;

	if( IGameRoom.IsStarted() == true ||
		IGameRoom.Enter( this ) == false )
		throw ( new TSessionAbortException() );
}

// 유저 목록
void TUser::onGGUserListReq( TPacket& packet )
{
	IGameRoom.SendUserList( this );
}

// 채팅 중계
void TUser::onGGChatMessageReq( TPacket& packet )
{
	TPacket sendPacket( GG_CHATMESSAGE_ACK );
	TString message;

	packet >> message;
	sendPacket << account << message;

	IGameRoom.Broadcast( sendPacket, 0, true );
}

// 게임 준비
void TUser::onGGReadyReq( TPacket& packet )
{
	TPacket sendPacket( GG_READY_ACK );

	packet >> gameReady;

	sendPacket << GetAccount() << gameReady;
	IGameRoom.Broadcast( sendPacket, 0, true );
}

// 게임 시작
void TUser::onGGStartGameReq( TPacket& packet )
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
void TUser::onGGNewBlockReq( TPacket& packet )
{
	TPacket sendPacket( GG_NEWBLOCK_ACK );
	int block;

	packet >> block;
	sendPacket << GetAccount() << block;

	IGameRoom.Broadcast( sendPacket, this );
}

void TUser::onGGMoveBlockReq( TPacket& packet )
{
	TPacket sendPacket( GG_MOVEBLOCK_ACK );
	int x, y, dir;

	packet >> x >> y >> dir;
	sendPacket << GetAccount() << x << y << dir;

	IGameRoom.Broadcast( sendPacket, this, true );
}

void TUser::onGGFixBlockReq( TPacket& packet )
{
	TPacket sendPacket( GG_FIXBLOCK_ACK );
	int x, y, dir;

	packet >> x >> y >> dir;
	sendPacket << GetAccount() << x << y << dir;

	IGameRoom.Broadcast( sendPacket, this, true );
}


// 게임 종료
void TUser::onGGGameOverReq( TPacket& packet )
{
	TPacket sendPacket( GG_GAMEOVER_ACK );

	sendPacket << account;
	IGameRoom.Broadcast( sendPacket );
}