#pragma once
#include "TServerStd.h"
#include "TServerObj.h"
#define  STRING_BLOCK_SIZE		48

class TStaticString: public TSingleton < TStaticString >
{
private:
	friend class TSingleton<TStaticString>;
public:
	bool ConvertAnsiStringToWideCch( WCHAR* wstrDestination, const CHAR* strSource, int cchDestChar );
	bool ConvertWideStringToAnsiCch( CHAR* strDestination, const WCHAR* wstrSource, int cchDestChar );
public:
	TStaticString(void);
	virtual ~TStaticString(void);
};
#define IString TStaticString::GetInstance() 

class TString : public TServerObj
{
public:
	TString();
	TString( TString& source );
	TString( LPTSTR str );
	TString( LPCTSTR str );
	TString( int n, bool hex = false );
	virtual ~TString();

	void		format( LPCTSTR strFormat, ... );
	int			length(){ return stringLength; }

	LPTSTR		getBuffer();

	bool		isEmpty();
	void		empty();

	TCHAR	getAt( int nIndex );
	void		setAt( int nIndex, TCHAR ch );
	void		left( int nCount );
	void		right( int nCount );
	void		makeUpper();
	void		makeLower();

	int			compareTo( TString& str );
	int			compareTo( LPCTSTR str );
	int			compareTo( TString& str, int count );
	int			compareTo( LPCTSTR str, int count );

	static	LPCWSTR		toWideChar( LPCSTR str );
	static	LPCSTR		toMultiByte( LPCWSTR str );

	const	TString&		operator = ( TString& str );
	const	TString&		operator = ( LPTSTR str );
	const	TString&		operator = ( LPCTSTR str );

	const	TString&		operator += ( TString& str );
	const	TString&		operator += ( LPTSTR str );

			TCHAR		operator [] ( int nIndex ) const;

						operator	LPTSTR() const;

	friend	bool		operator == ( TString& str1, TString& str2 );
	friend	bool		operator == ( TString& str1, LPTSTR str2 );
	friend	bool		operator == ( LPTSTR str1, TString& str2 );

	friend	bool		operator != ( TString& str1, TString& str2 );
	friend	bool		operator != ( TString& str1, LPTSTR str2 );
	friend	bool		operator != ( LPTSTR str1, TString& str2 );

	friend	TString		operator + ( TString& ls, LPTSTR rs );
	friend	TString		operator + ( LPTSTR ls, TString& rs );
	friend	TString		operator + ( TString& ls, TString& rs );

	friend	TString		operator + ( TString& ls, int n );
	friend	TString		operator + ( int n, TString& rs );
	friend	TString		operator + ( TString& ls, DWORD n );
	friend	TString		operator + ( DWORD n, TString& rs );

protected:
	void		allocData( int strLen );
	void		calcStringSize();

	LPTSTR		chData;
	int			stringLength;
	int			allocSize;
};
