#include "TSessionMgr.h"
#include "TUser.h"
#include "TBasisIOCP.h"
#include "TBaseObj.h"

void TSessionMgr::Create(TRTClass* pRTC  )
{		
	for( int iQueue = 0 ; iQueue < MAX_SESSION_COUNT ; iQueue++ )
	{
		TRTTypeObject*	m_pObj = pRTC->CreateObject();		
		m_QueueInactiveSession.Push( (TServerObj*)m_pObj );
	}
}

TSessionMgr::TSessionMgr()
{	
}

TSessionMgr::~TSessionMgr()
{
	while( m_SessionList.Size() > 0 )
	{
		RemoveSession( ( TBaseObj* )m_SessionList.PopHead() );
	}

	while( m_QueueInactiveSession.Size() > 0 )
	{
		TBaseObj* session = ( TBaseObj* )m_QueueInactiveSession.Pop();
		session->OnDestroy();
		SAFE_DEL(session );
	}	
}

void TSessionMgr::CreateNewSession( SOCKET socket, struct sockaddr FAR* addr )
{
	TBaseObj* newSession = 0;
	{
		TSynchronize sync( &m_QueueInactiveSession );
		newSession = dynamic_cast<TBaseObj*>(m_QueueInactiveSession.Pop());
		if( newSession == 0 )			return;
	}

	newSession->SetSocket( socket );
	newSession->SetSockAddr( addr );

	IBasisIOCP.AddHandleToIOCP( ( HANDLE )socket, ( DWORD )newSession );

	// 블록을 설정하여 Synchronize가 구역을 이탈시 해제토록 한다.
	{
		TSynchronize sync( &m_SessionList );
		newSession->OnCreate();
		m_SessionList.PushTail( newSession );
	}	
}

void TSessionMgr::RemoveSession( TSession* session )
{	
	{
		TSynchronize sync( &m_QueueInactiveSession );
		m_QueueInactiveSession.Push( session );
	}

	{
		TSynchronize sync( &m_SessionList );
		TList::Position pos;

		pos = m_SessionList.Find( session );
		if( m_SessionList.IsEnd( pos ) == true )
			return;

		session->OnDestroy();
		m_SessionList.RemoveItem( pos );
	}
	
}
