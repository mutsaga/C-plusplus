#pragma once
#include "TPacket.h"

class TSession : public TServerObj
{
public:
	virtual void			OnCreate();
	virtual	void			OnDestroy();

	virtual	void			Dispatch( DWORD bytesTransferred, OVERLAPPED* ov );			
	virtual	int				SendMessage( TPacket& packet , bool ttcp = false);
			int				SendMessage( unsigned short protocolID );

			bool			ConnectTo( char* address, int portNo );
			void			CloseConnection();

			SOCKET			GetSocketValue(){ return m_Socket; }
			bool			IsDisconnected();

			void			SetSockAddr( struct sockaddr FAR* addr );

	virtual	void			PacketParsing( TPacket& packet ){}
			bool			WaitForPacketReceive();
			void			DispatchReceive( DWORD bytesTransferred );

			void			SetSocket( SOCKET socket);

public:
			OVERLAPPED2		m_OverlappedSend;
			OVERLAPPED2		m_OverlappedRecv;
			char			m_strReceiveBuffer[PACKETBUFFERSIZE];
			int				m_iReceivedPacketSize;
			HANDLE			m_hRecvEvent;
			SOCKET			m_Socket;
			TString			m_strIPAddress;
			bool			m_bActive;
private:
			struct sockaddr FAR* 	m_SockAddr;
public:
	TSession();
	virtual ~TSession(void);
};
