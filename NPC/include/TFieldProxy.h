#pragma once
#include "TSession.h"

class TUser;
class TFieldProxy : public TSession
{
private:
	TUser*	 	m_pProxyClient;
	void		OnFSChatMsgAck( TPacket& packet );

public:
	virtual	void		PacketParsing( TPacket& packet );
	bool				ConnectToFieldServer( char* address, int port );


public:
	TFieldProxy( TUser* proxy );
	virtual ~TFieldProxy();
};
