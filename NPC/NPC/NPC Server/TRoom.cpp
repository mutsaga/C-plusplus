#include "stdafx.h"
#include "TRoom.h"
#include "User.h"
//#include "TProtocol.h"

TRoom::TRoom( int no, TString& t, int lc )
	: m_pMasterCUser( 0 ), m_iRoomNo( no ), m_iLimiteCount( lc )
{
	m_strTitle = t;
}

TRoom::~TRoom()
{
}

void TRoom::GeCUserCount( int* cur, int* max )
{
	*cur = m_pLisCUser.Size();
	*max = m_iLimiteCount;
}

bool TRoom::AddCUser( CUser* user )
{
	if( m_pLisCUser.Size() >= m_iLimiteCount )
		return false;

	TSynchronize sync( &m_pLisCUser );

	m_pLisCUser.PushTail( user );
	user->m_pRoom = (TGameRoom*)this;//TODO 이거 추가에요 확인하세요

	return true;
}

void TRoom::DeleteCUser( CUser* user )
{
	TSynchronize sync( &m_pLisCUser );
	TList::Position pos, posPrev;

	pos = m_pLisCUser.HeadPosition();
	while( m_pLisCUser.IsEnd( pos ) == false )
	{
		posPrev = pos;

		CUser* ss = ( CUser* )m_pLisCUser.GetItem( pos++ );

		if( user == ss )
		{
			m_pLisCUser.RemoveItem( posPrev );
			user->m_pRoom=NULL;//TODO 이거 추가에요 확인하세요

			break;
		}
	}
}

void TRoom::Broadcast( TPacket& packet, CUser* except, bool ttcp )
{
	TSynchronize sync( &m_pLisCUser );
	TList::Position pos;

	pos = m_pLisCUser.HeadPosition();
	while( m_pLisCUser.IsEnd( pos ) == false )
	{
		CUser* ss = ( CUser* )m_pLisCUser.GetItem( pos++ );

		if( ss == except )
			continue;

		ss->SendMessage( packet, ttcp );
	}
}

void TRoom::SendCUserList( CUser* user )
{
	//TSynchronize sync( &m_pLisCUser );
	//TList::Position pos;

	//TPacket sendPacket( GG_USERLIST_ACK );

	//sendPacket << m_pLisCUser.Size();

	//pos = m_pLisCUser.HeadPosition();
	//while( m_pLisCUser.IsEnd( pos ) == false )
	//{
	//	CUser* find = ( CUser* )m_pLisCUser.GetItem( pos++ );

	//	sendPacket << find->GetAccount();
	//}

	//user->SendMessage( sendPacket );
}

