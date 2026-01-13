#include "TFieldProxy.h"
#include "TProtocol.h"
#include "TBasisIOCP.h"
#include "TUser.h"

TFieldProxy::TFieldProxy( TUser* proxy ): m_pProxyClient( proxy )
{
}

TFieldProxy::~TFieldProxy()
{
	m_pProxyClient = 0;
}

bool TFieldProxy::ConnectToFieldServer( char* address, int port )
{
	if( ConnectTo( address, port ) == false )		return false;
	IBasisIOCP.AddHandleToIOCP( ( HANDLE )GetSocketValue(), ( DWORD )this );
	WaitForPacketReceive();
	return true;
}

void TFieldProxy::PacketParsing( TPacket& packet )
{
	if( m_pProxyClient == 0 )	return;
	try
	{
		switch( packet.GetID() )
		{
		case  FS_CHATMSG_ACK :			OnFSChatMsgAck( packet );		break;
		}
	}
	catch( TInvalidPacketException* ex )
	{
		delete ex;
	}
}

void TFieldProxy::OnFSChatMsgAck( TPacket& packet )
{
	packet.SetID( SC_CHATMSG_ACK );
	m_pProxyClient->SendMessage( packet );
}