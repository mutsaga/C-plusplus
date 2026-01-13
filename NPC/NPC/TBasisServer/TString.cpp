#include "TString.h"

bool TStaticString::ConvertAnsiStringToWideCch( WCHAR* wstrDestination, const CHAR* strSource, 
											   int cchDestChar )
{
	if( wstrDestination==NULL || strSource==NULL || cchDestChar < 1 )
		return false;

	int nResult = MultiByteToWideChar( CP_ACP, 0, strSource, -1, 
		wstrDestination, cchDestChar );
	wstrDestination[cchDestChar-1] = 0;

	if( nResult == 0 )
		return false;
	return true;
}
bool TStaticString::ConvertWideStringToAnsiCch( CHAR* strDestination, const WCHAR* wstrSource, 
											   int cchDestChar )
{
	if( strDestination==NULL || wstrSource==NULL || cchDestChar < 1 )
		return false;

	int nResult = WideCharToMultiByte( CP_ACP, 0, wstrSource, -1, strDestination, 
		cchDestChar*sizeof(CHAR), NULL, NULL );
	strDestination[cchDestChar-1] = 0;

	if( nResult == 0 )
		return false;
	return true;
}

TStaticString::TStaticString(void)
{
}

TStaticString::~TStaticString(void)
{
}
TString::TString()
	: chData( 0 ), stringLength( 0 ), allocSize( 0 )
{
	allocData( STRING_BLOCK_SIZE );
}

TString::TString( TString& source )
	: chData( 0 ), stringLength( 0 ), allocSize( 0 )
{
	allocData( source.stringLength + 1 );

	_tcscpy( chData, source.chData );

	stringLength = source.stringLength;
}

TString::TString( LPTSTR str )
	: chData( 0 ), stringLength( 0 ), allocSize( 0 )
{
	*this = str;
}

TString::TString( LPCTSTR str )
	: chData( 0 ), stringLength( 0 ), allocSize( 0 )
{
	*this = str;
}

TString::TString( int n, bool hex )
	: chData( 0 ), stringLength( 0 ), allocSize( 0 )
{
	allocData( STRING_BLOCK_SIZE );

	if( hex == true )
		format( _T( "%x" ), n );
	else
		format( _T( "%d" ), n );
}

TString::~TString()
{
	if( chData != 0 )
		delete [] chData;
}

void TString::allocData( int strLen )
{
	if( strLen > allocSize )
	{
		while( strLen > allocSize )
			allocSize += STRING_BLOCK_SIZE;

		if( chData != 0 )
			delete [] chData;
		chData = new TCHAR [allocSize];

		::ZeroMemory( chData, allocSize );
	}
}

void TString::calcStringSize()
{
	int i;

	stringLength = 0;
	for( i = 0 ; i < allocSize ; i++, stringLength++ )
		if( chData[i] == 0 )
			break;
}

void TString::format( LPCTSTR strFormat, ... )
{
	TCHAR buffer[1024];		//  The maximum size of the buffer is 1024 bytes in wsprintf func.
	va_list args;

	va_start( args, strFormat );
	wvsprintf( buffer, strFormat, args );
	va_end( args );

	*this = buffer;
}

LPTSTR TString::getBuffer()
{
	return chData;
}

bool TString::isEmpty()
{
	if( chData == 0 || _tcslen( chData ) == 0 )
		return true;

	return false;
}

void TString::empty()
{
	if( chData == 0 )
		return;

	format( _T( "" ) );
}

TCHAR TString::getAt( int nIndex )
{
	if( nIndex >= stringLength )
		return 0;

	return chData[nIndex];
}

void TString::setAt( int nIndex, TCHAR ch )
{
	if( nIndex >= stringLength )
		return;

	chData[nIndex] = ch;
}

void TString::left( int nCount )
{
	chData[nCount] = 0;

	calcStringSize();
}

void TString::right( int nCount )
{
	LPTSTR temp = new TCHAR[stringLength + 1];
	int nOffset = stringLength - nCount;

	memcpy( temp, ( chData + nOffset ), sizeof( TCHAR ) * ( nCount + 1 ) );
	memcpy( chData, temp, sizeof( TCHAR ) * ( nCount + 1 ) );

	delete [] ( LPTSTR )temp;
	calcStringSize();
}

void TString::makeUpper()
{
	_tcsupr( chData );
}

void TString::makeLower()
{
	_tcslwr( chData );
}

int TString::compareTo( TString& str )
{
	return _tcscmp( getBuffer(), str.getBuffer() );
}

int TString::compareTo( LPCTSTR str )
{
	return _tcscmp( getBuffer(), str );
}

int TString::compareTo( TString& str, int count )
{
	return _tcsncmp( getBuffer(), str.getBuffer(), count );
}

int TString::compareTo( LPCTSTR str, int count )
{
	return _tcsncmp( getBuffer(), str, count );
}

LPCWSTR TString::toWideChar( LPCSTR str )
{
	static	WCHAR		wideCharBuff[1024];
	int len = strlen( str );

	::MultiByteToWideChar( CP_ACP, 0, str, -1, wideCharBuff, len + 1 );

	return wideCharBuff;
}

LPCSTR TString::toMultiByte( LPCWSTR str )
{
	static	CHAR		multiByteBuff[1024];
	int len = wcslen( str );

	::WideCharToMultiByte( CP_ACP, 0, str, -1, multiByteBuff, len + 1, 0, 0 );

	return multiByteBuff;
}

const TString& TString::operator = ( TString& str )
{
	*this = str.getBuffer();

	return *this;
}

const TString& TString::operator = ( LPTSTR str )
{
	stringLength = _tcslen( str );
	allocData( stringLength + 1 );

	_tcscpy( chData, str );	

	calcStringSize();

	return *this;
}

const TString& TString::operator = ( LPCTSTR str )
{
	stringLength = _tcslen( str );
	allocData( stringLength + 1 );

	_tcscpy( chData, str );	

	calcStringSize();

	return *this;
}

const TString& TString::operator += ( TString& str )
{
	LPTSTR temp = new TCHAR[allocSize];

	//  Save my string value.
	_tcscpy( temp, chData );

	//  Resizing memory.
	stringLength += str.stringLength;
	allocData( stringLength + 1 );

	//  Recover my string.
	_tcscpy( chData, temp );

	//  Add new string to mine.
	_tcscat( chData, str.chData );

	delete [] ( LPTSTR )temp;

	calcStringSize();

	return *this;
}

const TString& TString::operator += ( LPTSTR str )
{
	TString temp( str );
	
	return ( *this += temp );
}

TCHAR TString::operator [] ( int nIndex ) const
{
	if( nIndex >= stringLength )
		return 0;

	return chData[nIndex];
}

TString::operator LPTSTR() const
{
	return chData;
}

bool operator == ( TString& str1, TString& str2 )
{
	return ( str1.compareTo( str2 ) == 0 );
}

bool operator == ( TString& str1, LPTSTR str2 )
{
	return ( str1.compareTo( str2 ) == 0 );
}

bool operator == ( LPTSTR str1, TString& str2 )
{
	return ( str2.compareTo( str1 ) == 0 );
}

bool operator != ( TString& str1, TString& str2 )
{
	return ( str1.compareTo( str2 ) != 0 );
}

bool operator != ( TString& str1, LPTSTR str2 )
{
	return ( str1.compareTo( str2 ) != 0 );
}

bool operator != ( LPTSTR str1, TString& str2 )
{
	return ( str2.compareTo( str1 ) != 0 );
}

TString operator + ( TString& ls, TString& rs )
{
	TString ret;

	ret = ls;
	ret += rs;

	return ret;
}

TString operator + ( TString& ls, LPTSTR rs )
{
	TString ret;

	ret = ls;
	ret += rs;

	return ret;
}

TString operator + ( LPTSTR ls, TString& rs )
{
	TString ret;

	ret = ls;
	ret += rs;

	return ret;
}

TString operator + ( TString& ls, int n )
{
	TString ret, temp;

	temp.format( _T( "%d" ), n );
	ret = ls + temp;

	return ret;
}

TString operator + ( int n, TString& rs )
{
	TString ret, temp;

	temp.format( _T( "%d" ), n );
	ret = temp + rs;

	return ret;
}

TString operator + ( TString& ls, DWORD n )
{
	TString ret, temp;

	temp.format( _T( "%d" ), n );
	ret = ls + temp;

	return ret;
}

TString operator + ( DWORD n, TString& rs )
{
	TString ret, temp;

	temp.format( _T( "%d" ), n );
	ret = temp + rs;

	return ret;
}
