#include "TBasisIOCP.h"

// IOCP »ý¼º
bool TBasisIOCP::Init()
{
	m_hIOCP = ::CreateIoCompletionPort( INVALID_HANDLE_VALUE, 0, 0, WORKER_THREAD_COUNT );
	if( m_hIOCP == 0 ) 	return false;

	for( int iThread = 0 ; iThread < WORKER_THREAD_COUNT ; iThread++ )
	{
		SAFE_NEW( m_pWorkerThread[iThread], TWorkThread() );
		m_pWorkerThread[iThread]->CreateThread();
	}

	return true;
}
bool TBasisIOCP::Run()
{
	return true;
}
// IOCP ¼Ò¸ê
bool TBasisIOCP::Release()
{
	for( int iThread = 0 ; iThread < WORKER_THREAD_COUNT ; iThread++ )
	{
		SAFE_DEL( m_pWorkerThread[iThread] );
	}
	return true;
}
HANDLE TBasisIOCP::GetWorkerIOCPHandle()
{
	return m_hIOCP;
}

bool TBasisIOCP::AddHandleToIOCP( HANDLE handle, DWORD keyValue )
{
	::CreateIoCompletionPort( handle, m_hIOCP, keyValue, 0 );

	return true;
}

TBasisIOCP::TBasisIOCP(void)
{
	m_hIOCP = NULL;
}

TBasisIOCP::~TBasisIOCP(void)
{
	Release();
}
