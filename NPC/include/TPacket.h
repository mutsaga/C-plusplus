#pragma once
#include "TException.h"
#include "TString.h"

#define		PACKETBUFFERSIZE	8192
#define		PACKETHEADERSIZE	4

class TPacket : public TServerObj
{
public:
		TPacket();
		TPacket( unsigned short idValue );
		TPacket( const TPacket& source );
virtual ~TPacket();

		bool			IsValidHeader();
		bool			IsValidPacket();

		TPacket&		SetID( unsigned short ID );
		unsigned short	GetID();
		unsigned short	GetDataFieldSize();
		int				GetPacketSize(){ return ( GetDataFieldSize() + PACKETHEADERSIZE ); }
		int				GetReceivedSize(){ return m_iReceivedSize; }

		void			Clear( int bufferSize = PACKETBUFFERSIZE );

		char*			GetPacketBuffer(){ return m_strPacketBuffer; }
		void			CopyToBuffer( char* buff, int size );

		TPacket&	operator = ( TPacket& packet );

		TPacket&	operator << ( bool arg );
		TPacket&	operator << ( int arg );
		TPacket&	operator << ( long arg );
		TPacket&	operator << ( DWORD arg );
		TPacket&	operator << ( __int64 arg );
		TPacket&	operator << ( LPTSTR arg );
		TPacket&	operator << ( TString arg );
		TPacket&	operator << ( TPacket& arg );
	
		TPacket&	operator >> ( bool& arg );
		TPacket&	operator >> ( int& arg );
		TPacket&	operator >> ( long& arg );
		TPacket&	operator >> ( DWORD& arg );
		TPacket&	operator >> ( __int64& arg );
		TPacket&	operator >> ( LPTSTR arg );
		TPacket&	operator >> ( TString& arg );
		TPacket&	operator >> ( TPacket& arg );

		void		ReadData( void* buffer, int size );
		void		WriteData( void* buffer, int size );

public:
		typedef struct
		{
			unsigned short*		dataSize;
			unsigned short*		protocolID;
		} HEADER;

		HEADER		m_PacketHeader;
		char		m_strPacketBuffer[PACKETBUFFERSIZE];
		char*		m_pstrDataField;
		char*		m_pstrReadPosition, *m_pstrWritePosition;
		char*		m_pstrEndOfDataField;
		int			m_iReceivedSize;
};

