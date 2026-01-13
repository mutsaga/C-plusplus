#ifndef TBASIS_SERVER
#define TBASIS_SERVER

#include <Winsock2.h>
#include <windows.h>
#include <TCHAR.H>
#include <set>
#include <list>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <bitset>
#include <limits>
#include <functional>
#include "TBasisSmartHandle.h"
#include "TBasisSmartPtr.h"

using namespace std;

#pragma comment( lib, "ws2_32.lib")

#define SAFE_ZERO(A)						{ A = 0; }
#define SAFE_NEW(A, B)					{ if (!A) A = new B; }
#define SAFE_DEL(A)						{ if (A) delete A; (A)=NULL; }
#define SAFE_ARRAY_NEW(A, B, C)		{ if (!A && C) A = new B[C]; }
#define SAFE_ARRAY_DEL(A)				{ if (A) delete [] A; (A)=NULL; }
#define SAFE_REL(A)						{ if(A) { (A)->Release(); (A)=NULL; } }
#define NEW_CLEAR( A, B )				{ if (!A) A = new B; if(A) memset( A, 0, sizeof(B) ); };
#define NEW_ARRAY_CLEAR( A, B, C )	{ if (!A && C) A = new B[C]; if(A) memset( A, 0, sizeof(B)*C ); };
#define SAFE_RUN(A)						{ if (A) (A)->Run(); }
#define WORKER_THREAD_COUNT			3
#define MAX_SESSION_COUNT			500

#define ASYNCFLAG_SEND				0x01
#define ASYNCFLAG_RECEIVE				0x02

#ifdef _DEBUG
		#define  DebugAssert( exp ) { if( exp == false ) __asm int 3 }
#else
		#define  DebugAssert( exp ) { exp; }
#endif

typedef vector<basic_string<TCHAR>>	TCHAR_STRING_VECTOR;
typedef list<basic_string<TCHAR>>	TCHAR_STRING_LIST;
typedef basic_string<TCHAR>			TCHAR_STRING;
typedef vector<DWORD>				DWORD_VECTOR;
typedef list<DWORD>					DWORD_LIST;
typedef list< HANDLE >				HANDLE_LIST;
typedef list< HANDLE >::iterator	HANDLE_ITOR;

template<class T> class TSingleton
{		
public:
	static T& GetInstance() 
	{		
		static T theSingleInstance;  
      	return theSingleInstance; 
	}	
};

template<typename TContainer>
inline void stl_wipe(TContainer& container)
{
	for( TContainer::iterator i = container.begin() ; i != container.end() ; ++i )
	{
		SAFE_DEL(*i);
	}		
	container.Clear();
}

template<typename T>
void stl_wipe_vector(vector<T>& rVector)
{
	vector<T> emptyData;
	rVector.swap( emptyData );
}


typedef struct OVERLAPPED2 : OVERLAPPED
{
	DWORD		flags;
} OVERLAPPED2;


enum VerifyResult
{
	VR_Success,
	VR_ConnectingAccount,
	VR_InvalidAccount,
	VR_InvalidPassword
};

static CRITICAL_SECTION    g_cs;
//--------------------------------------------------------------------------------------
// Automatically enters & leaves the CS upon object creation/deletion
//--------------------------------------------------------------------------------------
class DXUTLock
{	
public:
	inline  DXUTLock()
	{
		EnterCriticalSection( &g_cs );
	}
	inline  ~DXUTLock()
	{
		LeaveCriticalSection( &g_cs );
	}
};

//--------------------------------------------------------------------------------------
// Helper macros to build member functions that access member variables with thread safety
//--------------------------------------------------------------------------------------
#define SET_ACCESSOR( x, y )       inline void Set##y( x t )   { DXUTLock l; m_##y = t; };
#define GET_ACCESSOR( x, y )       inline x Get##y()           { DXUTLock l; return m_##y; };
#define GET_SET_ACCESSOR( x, y )   SET_ACCESSOR( x, y ) GET_ACCESSOR( x, y )

#define SETP_ACCESSOR( x, y )      inline void Set##y( x* t )  { DXUTLock l; m_##y = *t; };
#define GETP_ACCESSOR( x, y )      inline x* Get##y()          { DXUTLock l; return &m_##y; };
#define GETP_SETP_ACCESSOR( x, y ) SETP_ACCESSOR( x, y ) GETP_ACCESSOR( x, y )



#endif