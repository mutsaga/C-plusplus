#include "TGameRoom.h"

#include "TUser.h"
#include "TProtocol.h"

TGameRoom::TGameRoom() : TRoom( 0, TString(_T( "Game room" )), 999 ), m_IsStartedGame( false )
{
}

TGameRoom::~TGameRoom()
{
}

bool TGameRoom::Enter( TUser* user )
{
	if( AddUser( user ) == false )
		return false;

	TPacket sendPacket( GG_ENTERGAMEROOM_ACK );

	sendPacket << ( bool )false << user->GetAccount();
	Broadcast( sendPacket, user );

	sendPacket.Clear();
	sendPacket.SetID( GG_ENTERGAMEROOM_ACK ) << ( bool )true << user->GetAccount();
	user->SendMessage( sendPacket );

	return true;
}

void TGameRoom::Leave( TUser* user )
{
	TPacket sendPacket( GG_LEAVEGAMEROOM_ACK );

	sendPacket << user->GetAccount();
	Broadcast( sendPacket );

	DeleteUser( user );

	if( m_pListUser.Size() == 0 )
		m_IsStartedGame = false;
}

bool TGameRoom::StartGame()
{
	TList::Position pos;

	pos = m_pListUser.HeadPosition();
	while( m_pListUser.IsEnd( pos ) == false )
	{
		TUser* user = ( TUser* )m_pListUser.GetItem( pos++ );

		if( user->IsGameReady() == false )
			return false;
	}

	m_IsStartedGame = true;

	return true;
}
