#include "TAcceptor.h"
#include "TSessionMgr.h"

bool	TAcceptor::m_bThreadLoop = true;

bool TAcceptor::Init()
{
	m_Socket.Init();	
	return true;
}
bool TAcceptor::SetAcceptor(TString strAddress, int iPort )
{	
	if( !m_Socket.CreateSocket( strAddress, iPort ))	return false;
	CreateThread();
	return true;
}
bool TAcceptor::Run()
{
	SOCKET socketAccept;
	struct timeval timeout;
	struct sockaddr addr;

	timeout.tv_sec  = 0;
	timeout.tv_usec = 5;

	while( m_bThreadLoop == true )
	{
		socketAccept = m_Socket.AcceptConnection( timeout, &addr );

		if( socketAccept != INVALID_SOCKET )
			ISessionMgr.CreateNewSession( socketAccept, &addr );
	}

	return true;
}
bool TAcceptor::Release()
{
	return true;
}
TAcceptor::TAcceptor(void)
{
}

TAcceptor::~TAcceptor(void)
{
	m_bThreadLoop = false;
	::WaitForSingleObject( m_hThread, 1000 );
}
