#include "TWorkThread.h"
#include "TSessionMgr.h"
#include "TBasisIOCP.h"

bool	TWorkThread::m_bThreadLoop = true;


bool TWorkThread::Init()
{
	return true;
}
bool TWorkThread::Run()
{
	DWORD bytesTransfer, keyValue;
	LPOVERLAPPED overlapped;
	BOOL retVal;
	HANDLE handleIOCP = IBasisIOCP.GetWorkerIOCPHandle();

	while( m_bThreadLoop == true )
	{
		retVal = ::GetQueuedCompletionStatus( handleIOCP, &bytesTransfer, &keyValue, &overlapped, INFINITE );

		if( retVal == TRUE && keyValue != 0 && bytesTransfer != 0 && overlapped != 0 )
		{
			TBaseObj* session = ( TBaseObj* )keyValue;			
			try
			{
				session->Dispatch( bytesTransfer, overlapped );
			}
			catch( TSessionAbortException* ex )
			{
				ISessionMgr.RemoveSession( session );

				delete ex;
			}
			catch( ... )
			{
				DebugAssert( false );
			}
		}
		else
		{
			if( keyValue != 0 && GetLastError() != ERROR_OPERATION_ABORTED )
				ISessionMgr.RemoveSession( ( TSession* )keyValue );
		}
	}
	return true;
}
bool TWorkThread::Release()
{
	return true;
}


TWorkThread::TWorkThread(void)
{
}

TWorkThread::~TWorkThread(void)
{
	m_bThreadLoop = false;
	::WaitForSingleObject( m_hThread, 1000 );
}
