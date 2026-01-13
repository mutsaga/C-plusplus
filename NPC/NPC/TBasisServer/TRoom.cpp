#include "TRoom.h"

#include "TUser.h"
#include "TProtocol.h"

TRoom::TRoom( int no, TString& t, int lc )
	: m_pMasterUser( 0 ), m_iRoomNo( no ), m_iLimiteCount( lc )
{
	m_strTitle = t;
}

TRoom::~TRoom()
{
}

void TRoom::GetUserCount( int* cur, int* max )
{
	*cur = m_pListUser.Size();
	*max = m_iLimiteCount;
}

bool TRoom::AddUser( TUser* user )
{
	if( m_pListUser.Size() >= m_iLimiteCount )
		return false;

	TSynchronize sync( &m_pListUser );

	m_pListUser.PushTail( user );

	return true;
}

void TRoom::DeleteUser( TUser* user )
{
	TSynchronize sync( &m_pListUser );
	TList::Position pos, posPrev;

	pos = m_pListUser.HeadPosition();
	while( m_pListUser.IsEnd( pos ) == false )
	{
		posPrev = pos;

		TUser* ss = ( TUser* )m_pListUser.GetItem( pos++ );

		if( user == ss )
		{
			m_pListUser.RemoveItem( posPrev );
			break;
		}
	}
}

void TRoom::Broadcast( TPacket& packet, TUser* except, bool ttcp )
{
	TSynchronize sync( &m_pListUser );
	TList::Position pos;

	pos = m_pListUser.HeadPosition();
	while( m_pListUser.IsEnd( pos ) == false )
	{
		TUser* ss = ( TUser* )m_pListUser.GetItem( pos++ );

		if( ss == except )
			continue;

		ss->SendMessage( packet, ttcp );
	}
}

void TRoom::SendUserList( TUser* user )
{
	TSynchronize sync( &m_pListUser );
	TList::Position pos;

	TPacket sendPacket( GG_USERLIST_ACK );

	sendPacket << m_pListUser.Size();

	pos = m_pListUser.HeadPosition();
	while( m_pListUser.IsEnd( pos ) == false )
	{
		TUser* find = ( TUser* )m_pListUser.GetItem( pos++ );

		sendPacket << find->GetAccount();
	}

	user->SendMessage( sendPacket );
}

