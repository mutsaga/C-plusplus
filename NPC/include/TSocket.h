#pragma once
#include "TServerObj.h"
#include "TException.h"

class TSocket : public TServerObj
{
protected:
	SOCKET		m_ListenSocket;
public:
	bool		Init();
	bool		Run();
	bool		Release();
	bool		CreateSocket( TString ipAddr, int portNo, int backlogCount = SOMAXCONN );
	bool		CreateSocket( int portNo, int backlogCount = SOMAXCONN );
	void		CloseSocket();

	SOCKET		GetListenSocket() { return m_ListenSocket; }	
	SOCKET		AcceptConnection( struct timeval timeout, struct sockaddr FAR* addr ); 
public:
	TSocket(void);
	virtual ~TSocket(void);
};
