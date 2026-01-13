#include "TPacket.h"
#include <stdio.h>
#include "TString.h"

TPacket::TPacket()
	: m_pstrDataField( 0 ), m_pstrReadPosition( 0 ), m_pstrWritePosition( 0 ), m_iReceivedSize( 0 )
{
	Clear();
}

TPacket::TPacket( unsigned short idValue )
	: m_pstrDataField( 0 ), m_pstrReadPosition( 0 ), m_pstrWritePosition( 0 ), m_iReceivedSize( 0 )
{
	Clear();
	SetID( idValue );
}

TPacket::TPacket( const TPacket& source )
	: m_pstrDataField( 0 ), m_pstrReadPosition( 0 ), m_pstrWritePosition( 0 ),
	 m_iReceivedSize( 0 )
{
	Clear();
	DebugAssert( m_pstrReadPosition <= m_pstrEndOfDataField );

	::CopyMemory( m_strPacketBuffer, source.m_strPacketBuffer, PACKETBUFFERSIZE );

	DebugAssert( m_pstrReadPosition <= m_pstrEndOfDataField );

	m_iReceivedSize = source.m_iReceivedSize;


	DWORD offset;

	offset = ( DWORD )source.m_pstrReadPosition - ( DWORD )source.m_pstrDataField;
	m_pstrReadPosition += offset;

	DebugAssert( m_pstrReadPosition <= m_pstrEndOfDataField );

	offset = ( DWORD )source.m_pstrWritePosition - ( DWORD )source.m_pstrDataField;
	m_pstrWritePosition += offset;
}

TPacket::~TPacket()
{
}

bool TPacket::IsValidHeader()
{
	if( GetPacketSize() >= PACKETHEADERSIZE )
		return true;

	return false;
}

bool TPacket::IsValidPacket()
{
	if( IsValidHeader() == false || m_iReceivedSize < PACKETHEADERSIZE || m_iReceivedSize < GetDataFieldSize() )
		return false;

	return true;
}

void TPacket::Clear( int bufferSize )
{
	::ZeroMemory( m_strPacketBuffer, bufferSize );

	m_PacketHeader.dataSize	= ( unsigned short* )m_strPacketBuffer + 0;					//  packetSize size = 2
	m_PacketHeader.protocolID = ( unsigned short* )( ( char* )m_strPacketBuffer + 2 );		//  protocolID size	= 2

	m_pstrDataField = &m_strPacketBuffer[2 + 2];
	m_pstrReadPosition = m_pstrWritePosition = m_pstrDataField;
	m_pstrEndOfDataField = &m_pstrDataField[bufferSize];

	DebugAssert( m_pstrReadPosition <= m_pstrEndOfDataField );

	SetID( 0 );

	m_iReceivedSize = 0;
}

TPacket& TPacket::SetID( unsigned short ID )
{
	*m_PacketHeader.protocolID = ID;

	return *this;
}

unsigned short TPacket::GetID()
{
	return *m_PacketHeader.protocolID;
}

unsigned short TPacket::GetDataFieldSize()
{
	return *m_PacketHeader.dataSize;
}

void TPacket::CopyToBuffer( char* buff, int size )
{
	Clear();
	::CopyMemory( m_strPacketBuffer + m_iReceivedSize, buff, size );
	m_iReceivedSize += size;
}

void TPacket::ReadData( void* buffer, int size ) 
{
	if( m_pstrReadPosition + size > m_pstrDataField + GetDataFieldSize() )
	{
		TException Exception(_T("TPacket::ReadData"));	
	}
	if( m_pstrReadPosition + size > m_pstrEndOfDataField  )
	{
		TException Exception(_T("TPacket::ReadData"));
	}
	::CopyMemory( buffer, m_pstrReadPosition, size );
	m_pstrReadPosition += size;
}

void TPacket::WriteData( void* buffer, int size ) 
{
	if( m_pstrWritePosition + size > m_pstrEndOfDataField )
	{
		TException Exception(_T("TPacket::WriteData"));
	}
	::CopyMemory( m_pstrWritePosition, buffer, size );
	m_pstrWritePosition += size;
	m_iReceivedSize += size;

	*m_PacketHeader.dataSize += size;
}

TPacket& TPacket::operator = ( TPacket& packet )
{
	::CopyMemory( m_pstrDataField, packet.m_pstrDataField, packet.GetDataFieldSize() );

	*m_PacketHeader.protocolID = packet.GetID();
	*m_PacketHeader.dataSize   = packet.GetDataFieldSize();

	return *this;
}

TPacket& TPacket::operator << ( LPTSTR arg )
{
	WriteData( arg, lstrlen( arg ) * sizeof( TCHAR ) + sizeof( TCHAR ) );

	return *this;
}

TPacket& TPacket::operator >> ( LPTSTR arg )
{
	int iSize = sizeof( TCHAR );
	ReadData( arg, lstrlen( ( LPTSTR )m_pstrReadPosition ) * iSize + iSize );
	
	return *this;
}
TPacket& TPacket::operator << ( TString arg )
{
	return ( *this << arg.getBuffer() );
}

TPacket& TPacket::operator >> ( TString& arg )
{
	TCHAR buff[2048];

	*this >> buff;
	arg = buff;

	return *this;
}

TPacket& TPacket::operator << ( TPacket& arg )
{
	unsigned int idValue = arg.GetID();
	unsigned int size = arg.GetDataFieldSize();

	WriteData( &idValue, sizeof( unsigned int ) );
	WriteData( &size, sizeof( unsigned int ) );
	WriteData( arg.m_pstrDataField, size );

	return *this;
}

TPacket& TPacket::operator >> ( TPacket& arg )
{
	int idValue, size;
	char buffer[PACKETBUFFERSIZE];

	ReadData( &idValue, sizeof( int ) );
	ReadData( &size, sizeof( int ) );

	ReadData( buffer, size );

	arg.SetID( idValue );
	arg.WriteData( buffer, size );

	return *this;
}

TPacket& TPacket::operator << ( bool arg )
{
	WriteData( &arg, sizeof( bool ) );

	return *this;
}

TPacket& TPacket::operator >> ( bool& arg )
{
	ReadData( &arg, sizeof( bool ) );

	return *this;
}


TPacket& TPacket::operator << ( int arg )
{
	WriteData( &arg, sizeof( int ) );

	return *this;
}

TPacket& TPacket::operator >> ( int& arg )
{
	ReadData( &arg, sizeof( int ) );

	return *this;
}

TPacket& TPacket::operator << ( long arg )
{
	WriteData( &arg, sizeof( long ) );

	return *this;
}

TPacket& TPacket::operator >> ( long& arg )
{
	ReadData( &arg, sizeof( long ) );

	return *this;
}

TPacket& TPacket::operator << ( DWORD arg )
{
	WriteData( &arg, sizeof( DWORD ) );

	return *this;
}

TPacket& TPacket::operator >> ( DWORD& arg )
{
	ReadData( &arg, sizeof( DWORD ) );

	return *this;
}

TPacket& TPacket::operator << ( __int64 arg )
{
	WriteData( &arg, sizeof( __int64 ) );

	return *this;
}

TPacket& TPacket::operator >> ( __int64& arg )
{
	ReadData( &arg, sizeof( __int64 ) );

	return* this;
}