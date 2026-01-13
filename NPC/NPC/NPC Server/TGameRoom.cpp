#include "stdafx.h"
#include "TGameRoom.h"
#include "User.h"
//#include "TProtocol.h"

TGameRoom::TGameRoom() : TRoom( 0, TString(_T( "Game room" )), 100 ), m_IsStartedGame( false )
{
}

TGameRoom::~TGameRoom()
{
}

bool TGameRoom::Enter( CUser* user )
{
	//if( AddCUser( user ) == false )
	//	return false;

	//TPacket sendPacket( GG_ENTERGAMEROOM_ACK );

	//sendPacket << ( bool )false << user->GetAccount();
	//Broadcast( sendPacket, user );

	//sendPacket.Clear();
	//sendPacket.SetID( GG_ENTERGAMEROOM_ACK ) << ( bool )true << user->GetAccount();
	//user->SendMessage( sendPacket );

	return true;
}

void TGameRoom::Leave( CUser* user )
{
	//TPacket sendPacket( GG_LEAVEGAMEROOM_ACK );

	//sendPacket << user->GetAccount();
	//Broadcast( sendPacket );

	//DeleteCUser( user );

	//if( m_pLisCUser.Size() == 0 )
	//	m_IsStartedGame = false;
}

bool TGameRoom::StartGame()
{
	TList::Position pos;

	pos = m_pLisCUser.HeadPosition();
	while( m_pLisCUser.IsEnd( pos ) == false )
	{
		CUser* user = ( CUser* )m_pLisCUser.GetItem( pos++ );

		if( user->IsGameReady() == false )
			return false;
	}

	m_IsStartedGame = true;

	return true;
}
