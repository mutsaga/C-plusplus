#include "TThread.h"
#include "TThreadMgr.h"

TThread::TThread(): m_bStarted( false )
{
}

TThread::~TThread()
{
}

void TThread::CreateThread()
{
	if( m_bStarted == true )	return;
	m_hThread = IThreadMgr.Create( TThread::HandleRunner, this, &m_dwThredID );
	m_bStarted = true;
}

DWORD WINAPI TThread::HandleRunner( LPVOID parameter )
{
	TThread* thread = ( TThread* )parameter;
	SAFE_RUN( thread );
	return 0;
}