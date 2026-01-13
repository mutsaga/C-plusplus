#pragma once

#include "TRtty.h"
#include "TFieldProxy.h"
#include "TBaseObj.h"



class TUser : public TBaseObj
{
private:
	friend class TSessionMgr;
private:
	TFieldProxy*	m_pFieldProxy;
	TString			account;
	bool			gameReady;

private:
	void			OnSCVerifyAccountReq( TPacket& packet );
	void			OnSCChatMsgReq( TPacket& packet );
	void			onGGEnterGameRoomReq( TPacket& packet );
	void			onGGUserListReq( TPacket& packet );
	void			onGGChatMessageReq( TPacket& packet );

	void			onGGReadyReq( TPacket& packet );
	void			onGGStartGameReq( TPacket& packet );
	void			onGGNewBlockReq( TPacket& packet );
	void			onGGMoveBlockReq( TPacket& packet );
	void			onGGFixBlockReq( TPacket& packet );
	void			onGGGameOverReq( TPacket& packet );
	void			SetSocket( SOCKET socket);
	void			SetSockAddr( struct sockaddr FAR* addr );
	void			OnCreate();

public:
	
	virtual void	OnDestory();
	virtual	void	PacketParsing( TPacket& packet );
	
	
public:
	TString			GetAccount(){ return account; }
	bool			IsGameReady(){ return gameReady; }
	
	virtual TRTClass* GetRuntimeClass() const {  return &classTUser;   }
    TDECLARE_DYNAMIC(TUser)      
    TDECLARE_DYNCREATE(TUser)


protected:
	//TUser(SOCKET s=INVALID_SOCKET, struct sockaddr FAR* addr = 0 );
	TUser();
	virtual ~TUser(void);
};
