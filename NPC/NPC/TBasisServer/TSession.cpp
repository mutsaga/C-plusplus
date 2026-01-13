#include "TSession.h"
#include "TSynchronize.h"

TSession::TSession()
	: m_iReceivedPacketSize( 0 ), m_hRecvEvent( INVALID_HANDLE_VALUE )
{
	/*bool opt = true;
	::setsockopt( s, SOL_SOCKET, SO_KEEPALIVE, ( const char* )&opt, sizeof( opt ) );
	m_SockAddr = new ( struct sockaddr );
	SetSockAddr( addr );*/
	m_SockAddr = 0;
	m_bActive = false;
}

TSession::~TSession()
{
	delete m_SockAddr;

	::WSACloseEvent( m_hRecvEvent );

	if( m_Socket != INVALID_SOCKET )
		::closesocket( m_Socket );
}
void TSession::SetSocket( SOCKET socket)
{
	m_Socket = socket;
}
void TSession::OnCreate()
{
	if( m_Socket == INVALID_SOCKET )
		return;

	WaitForPacketReceive();

	if( m_Socket != INVALID_SOCKET )
	{
		SOCKADDR_IN m_SockAddr;
		int size = sizeof( m_SockAddr );
		if( ::getpeername( m_Socket, ( SOCKADDR* )&m_SockAddr, &size ) != SOCKET_ERROR )
		{
			CHAR* buff = ::inet_ntoa( m_SockAddr.sin_addr );				
			IString.ConvertAnsiStringToWideCch( m_strIPAddress, buff, strlen(buff)+1 );			
			//m_strIPAddress = TString( ::inet_ntoa( m_SockAddr.sin_addr ) );
		}
	}

	m_bActive = true;
}

void TSession::OnDestroy()
{
	::closesocket( m_Socket );
	m_Socket = INVALID_SOCKET;
	m_iReceivedPacketSize = 0;
}
void TSession::SetSockAddr( struct sockaddr FAR* addr )
{
	if( addr != 0 )
	{
		m_SockAddr = new ( struct sockaddr );
		::memcpy( m_SockAddr, addr, sizeof( struct sockaddr ) );
	}
}
bool TSession::ConnectTo( char* address, int portNo )
{
	CloseConnection();

	m_Socket = ::socket( AF_INET, SOCK_STREAM, 0 );
	if( m_Socket == INVALID_SOCKET )
		return false;

	unsigned long argp = 1;

	::ioctlsocket( m_Socket, FIONBIO, &argp );

	struct sockaddr_in serv_addr;

	::ZeroMemory( &serv_addr, sizeof( serv_addr ) );
	serv_addr.sin_family      = AF_INET;
	serv_addr.sin_addr.s_addr = inet_addr( address );
	serv_addr.sin_port        = htons( portNo );

	::connect( m_Socket, ( struct sockaddr* )&serv_addr, sizeof( serv_addr ) );

	fd_set fds;

	FD_ZERO( &fds );
	FD_SET( m_Socket, &fds );

	struct timeval t = { 1, 0 };

	::select( 0, 0, &fds, 0, &t );

	if( !FD_ISSET( m_Socket, &fds ) )
	{
		::closesocket( m_Socket );

		return false;
	}

	m_hRecvEvent = ::WSACreateEvent();

	if( m_Socket != INVALID_SOCKET )
	{
		SOCKADDR_IN m_SockAddr;
		int size = sizeof( m_SockAddr );

		if( ::getpeername( m_Socket, ( SOCKADDR* )&m_SockAddr, &size ) != SOCKET_ERROR )
		{
			CHAR* buff = ::inet_ntoa( m_SockAddr.sin_addr );				
			IString.ConvertAnsiStringToWideCch( m_strIPAddress, buff, strlen(buff)+1 );	
			//m_strIPAddress = TString( ::inet_ntoa( m_SockAddr.sin_addr ) );
		}
	}

	return true;
}

void TSession::CloseConnection()
{
	::shutdown( m_Socket, SD_BOTH );
	::closesocket( m_Socket );
	m_Socket = INVALID_SOCKET;

	m_iReceivedPacketSize = 0;
}

int TSession::SendMessage( TPacket& packet, bool ttcp )
{
	DWORD writtenBytes = 0;

	if( m_Socket == INVALID_SOCKET )
		return 0;

	::ZeroMemory( &m_OverlappedSend, sizeof( OVERLAPPED2 ) );
	m_OverlappedSend.flags = ASYNCFLAG_SEND;

	if( ttcp == true )
	{
		writtenBytes = ::sendto( m_Socket, packet.GetPacketBuffer(), packet.GetPacketSize(), 0, m_SockAddr, sizeof( struct sockaddr ) );
	}
	else if( !::WriteFile( ( HANDLE )m_Socket, packet.GetPacketBuffer(), packet.GetPacketSize(), &writtenBytes, ( LPOVERLAPPED )&m_OverlappedSend ) )
	{
		DWORD lastError = ::GetLastError();

		if( lastError != ERROR_IO_PENDING && lastError != ERROR_SUCCESS )
			return 0;
	}

	return writtenBytes;
}

int TSession::SendMessage( unsigned short protocolID )
{
	TPacket sendPacket( protocolID );
	return SendMessage( sendPacket );
}

bool TSession::WaitForPacketReceive()
{
	if( m_Socket == INVALID_SOCKET )
		return false;

	DWORD readBytes = 0;
	DWORD bufSize = PACKETBUFFERSIZE - m_iReceivedPacketSize;

	::ZeroMemory( &m_OverlappedRecv, sizeof( OVERLAPPED2 ) );
	m_OverlappedRecv.flags = ASYNCFLAG_RECEIVE;
	if( !::ReadFile( ( HANDLE )m_Socket, &m_strReceiveBuffer[m_iReceivedPacketSize], bufSize, &readBytes, ( LPOVERLAPPED )&m_OverlappedRecv ) )
	{
		DWORD lastError = ::GetLastError();

		if( lastError != ERROR_IO_PENDING && lastError != ERROR_SUCCESS )
			return false;
	}

	return true;
}

void TSession::Dispatch( DWORD bytesTransferred, OVERLAPPED* ov )
{
	OVERLAPPED2* overlapped = ( OVERLAPPED2* )ov;

	if( bytesTransferred == 0 )
		return;

	if( overlapped->flags == ASYNCFLAG_RECEIVE )
		DispatchReceive( bytesTransferred );
}

void TSession::DispatchReceive( DWORD bytesTransferred )
{
	TPacket receivedPacket;

	m_iReceivedPacketSize += bytesTransferred;

	while( m_iReceivedPacketSize > 0 )
	{
		receivedPacket.CopyToBuffer( m_strReceiveBuffer, m_iReceivedPacketSize );

		if( receivedPacket.IsValidPacket() == true && m_iReceivedPacketSize >= ( int )receivedPacket.GetPacketSize() )
		{
			//  Parsing
			PacketParsing( receivedPacket );

			unsigned char buffer[PACKETBUFFERSIZE];

			m_iReceivedPacketSize -= receivedPacket.GetPacketSize();
			if( m_iReceivedPacketSize > 0 )
			{
				::CopyMemory( buffer, ( m_strReceiveBuffer + receivedPacket.GetPacketSize() ), m_iReceivedPacketSize );
				::CopyMemory( m_strReceiveBuffer, buffer, m_iReceivedPacketSize );
			}
		}
		else
			break;
	}

	WaitForPacketReceive();
}

bool TSession::IsDisconnected()
{
	WSANETWORKEVENTS netEvent;
	bool ret;

	if( m_hRecvEvent == INVALID_HANDLE_VALUE )
		return false;

	::ZeroMemory( &netEvent, sizeof( netEvent ) );
	::WSAEventSelect( GetSocketValue(), m_hRecvEvent, FD_READ | FD_CLOSE );
	::WSAEnumNetworkEvents( GetSocketValue(), m_hRecvEvent, &netEvent );

	ret = ( ( netEvent.lNetworkEvents & FD_CLOSE ) == FD_CLOSE );

	return ret;
}
