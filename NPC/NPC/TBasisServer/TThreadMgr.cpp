#include "TThreadMgr.h"

TThreadMgr::TThreadMgr()
{
}

TThreadMgr::~TThreadMgr()
{
	HANDLE_ITOR pos;

	while( m_hThreadList.size() > 0 )
		m_hThreadList.erase( m_hThreadList.begin() );
}

void TThreadMgr::Join()
{
	HANDLE_ITOR pos, posPrev;

	pos = m_hThreadList.begin();
	while( pos != m_hThreadList.end() )
	{
		posPrev = pos++;

		::WaitForSingleObject( *posPrev, INFINITE );

		m_hThreadList.erase( posPrev );
	}
}

HANDLE TThreadMgr::Create( LPTHREAD_START_ROUTINE startAddress, LPVOID parameter, DWORD* threadID )
{
	HANDLE threadHandle;

	threadHandle = ::CreateThread( 0, 0, startAddress, parameter, 0, threadID );

	m_hThreadList.push_back( threadHandle );

	return threadHandle;
}
