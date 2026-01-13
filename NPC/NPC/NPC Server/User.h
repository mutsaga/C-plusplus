#pragma once

#include "TRtty.h"
#include "TFieldProxy.h"
#include "TBaseObj.h"

enum FSMProtocol
{
	FSMPrototocolBase = 0,
	GG_BASE = 100,
	FSM_CONNECTIONSUCCESS_ACK, FSM_CONNECTIONSUCCESS_REQ,

	FSM_NPCINFO_ACK,	FSM_NPCINFO_REQ,
	FSM_PCINFO_ACK,		FSM_PCINFO_REQ,
	FSM_MYPCINFO_ACK,	FSM_MYPCINFO_REQ,
	FSM_NPCINFONEW_REQ
	
};
class TGameRoom;//TODO 이거 추가에요 확인하세요 -> 이런식으로 이용하는게 전방선언이에요 주의깊게 확인!!
class CUser : public TBaseObj
{
private:
	friend class TSessionMgr;
private:
	TFieldProxy*	m_pFieldProxy ;
	POINT			characterPos ;					// 위치 좌표
	TString			account ;						// 계정 명
	bool			gameReady ;						// 준비 유/무 변수

private:
	void			ConnectionSuccessReq ( TPacket& packet );
	void			onNpcInfoReq ( TPacket& packet );
	void			onPcInfoReq ( TPacket& packet ); 
	void			onNpcInfoNewReq( TPacket& packet );

	void			SetSocket( SOCKET socket);
	void			SetSockAddr( struct sockaddr FAR* addr );
	void			OnCreate();

public:

	void		setPosition( int x, int y ){ characterPos.x = x; characterPos.y = y; }
	void		setPosition( POINT pos ){ characterPos = pos; }

	POINT		getPosition()	{ return characterPos; }
	
	virtual void	OnDestory();
	virtual	void	PacketParsing( TPacket& packet );
	
	
public:
	TString			GetAccount()	{ return account; }
	bool			IsGameReady()	{ return gameReady; }
	
	virtual TRTClass* GetRuntimeClass() const {  return &classCUser;   }
    TDECLARE_DYNAMIC(CUser)      
    TDECLARE_DYNCREATE(CUser)

	TGameRoom *m_pRoom; //TODO 이거 추가에요 확인하세요
//	CList	< Character*, Character* >  *m_plistCharacters;

	DWORD				m_SerialNumber ;				// 고유 숫자
protected:
	//CUser(SOCKET s=INVALID_SOCKET, struct sockaddr FAR* addr = 0 );
	CUser();
	virtual ~CUser(void);
};
