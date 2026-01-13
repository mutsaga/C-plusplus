#pragma once
#include "TUser.h"
#include "TQueue.h"
#include "TRtty.h"

class TSessionMgr: public TSingleton < TSessionMgr >
{
private:
	friend class  TSingleton<TSessionMgr>;
	TList			m_SessionList;
	TQueue		m_QueueInactiveSession;
public:
	void		Create( TRTClass* pRTC = NULL );
	void		CreateNewSession( SOCKET socket, struct sockaddr FAR* addr = 0 );
	void		RemoveSession( TSession* session );

public:
	TSessionMgr(void);
	virtual ~TSessionMgr(void);
};
#define ISessionMgr TSessionMgr::GetInstance() 