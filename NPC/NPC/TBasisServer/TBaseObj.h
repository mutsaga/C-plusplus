#pragma once
#include "TSession.h"

class TBaseObj : public TSession
{
public:
	virtual void	OnCreate() = 0;
	virtual void	SetSocket( SOCKET socket) = 0;
	virtual void	SetSockAddr( struct sockaddr FAR* addr ) = 0;
public:
	TBaseObj(void);
	~TBaseObj(void);
};
