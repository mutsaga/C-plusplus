#include "TSocket.h"
#include "TString.h"

bool TSocket::Init()
{
	return true;
}
bool TSocket::Run()
{
	return true;
}
bool TSocket::Release()
{
	return true;
}
bool TSocket::CreateSocket( TString strAddress, int portNo, int backlogCount )
{
		WSADATA wsaData;

	if( ::WSAStartup( MAKEWORD( 2, 2 ), &wsaData ) != 0 )
		return false;

	if( wsaData.wVersion != MAKEWORD( 2, 2 ) )
	{
		::WSACleanup();
		return false;
	}

	struct sockaddr_in m_SockAddr;

	bool reuse = true, keepAlive = true;
	::ZeroMemory( &m_SockAddr, sizeof( m_SockAddr ) );
	m_SockAddr.sin_family			= AF_INET;
	m_SockAddr.sin_addr.s_addr	= ::htonl(INADDR_ANY);//::inet_addr( buff );
	m_SockAddr.sin_port			= ::htons( portNo );

	m_ListenSocket = ::socket( AF_INET, SOCK_STREAM, 0 );
	if( m_ListenSocket == INVALID_SOCKET )
	{
		::WSACleanup();

		return false;
	}
	::setsockopt( m_ListenSocket, SOL_SOCKET, SO_REUSEADDR, ( char* )&reuse, sizeof( reuse ) );
	::setsockopt( m_ListenSocket, SOL_SOCKET, SO_KEEPALIVE, ( char* )&keepAlive, sizeof( keepAlive ) );

	unsigned long argp = 1;

	::ioctlsocket( m_ListenSocket, FIONBIO, &argp );

	if( ::bind( m_ListenSocket, ( struct sockaddr * )&m_SockAddr, sizeof( m_SockAddr ) ) == SOCKET_ERROR )
	{
		::WSACleanup();

		return false;
	}
	if( ::listen( m_ListenSocket, backlogCount ) == SOCKET_ERROR )
	{
		::WSACleanup();

		return false;
	}

	return true;
}
bool TSocket::CreateSocket( int portNo, int backlogCount  )
{
	return true;
}
void TSocket::CloseSocket()
{	
}
SOCKET TSocket::AcceptConnection( struct timeval timeout, struct sockaddr FAR* addr  )
{
	fd_set fds;
	int len = sizeof( struct sockaddr );
	FD_ZERO( &fds );
	FD_SET( m_ListenSocket, &fds );

	if( ::select( 0, &fds, 0, 0, &timeout ) == SOCKET_ERROR )
	{
		TException Exception(_T("TSocket::AcceptConnection"));				
	}

	if( FD_ISSET( m_ListenSocket, &fds ) )
		return ::accept( m_ListenSocket, addr, &len );

	return INVALID_SOCKET;
}
TSocket::TSocket(void):  m_ListenSocket( INVALID_SOCKET )
{
}

TSocket::~TSocket(void)
{
	if( m_ListenSocket != INVALID_SOCKET )
		::closesocket( m_ListenSocket );
}
