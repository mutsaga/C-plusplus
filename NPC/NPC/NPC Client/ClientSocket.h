#pragma once
#include "TServerStd.h"
#include "TPacket.h"


enum WindowMessage
{
	WM_CLIENTSOCKET_BASE = 1242,
	WM_CLIENTSOCKET_CONNECT,
	WM_CLIENTSOCKET_CLOSE
};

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

class TClientSocket
{
public:
	typedef	void	( *CallbackRoutine )( TPacket& packet, TClientSocket* parent, void* arg );

public:
			TClientSocket();
	virtual ~TClientSocket();

	static	DWORD				getHostByName( char* name, char* host );

			bool				create( HWND notifyWnd, CallbackRoutine callback, void* arg = 0 );	// 소켓 초기 준비
			void				connectTo( char* address, int portNo );								// 서버 IP와 포트 입력 접속 시도
			void				close();															// 서버와 접속 종료

			int					sendPacket( TPacket& packet );
			void				selectEvent();
			
			static TClientSocket* GetInstance()
			{
				static TClientSocket client_instance;
				return &client_instance;
			}

private:
			void				onConnect( DWORD error );
			void				onClose();
			void				onReceive();				// 지속적인 수신 대기 상태

			CallbackRoutine		callbackFunc;

			SOCKET				socketValue;
			HWND				notificationWindow;					// 윈도우 핸들값
			char				receiveBuffer[PACKETBUFFERSIZE];	// 받은 패킷 정보
			int					receivedPacketSize;					// 받은 패킷 정보 크기

			WSAEVENT			recvEvent;							// 받은 패킷에 대한 이벤트값


			void*				callbackArg;

};

#define IClientSocket TClientSocket::GetInstance()
