#include "TSynchronize.h"
#include "TServerObj.h"

TSynchronize::TSynchronize( TServerObj* obj ) : m_pServerObj( obj )
{
	if( m_pServerObj == 0 )		return;
	::EnterCriticalSection( &m_pServerObj->m_CS );
}

TSynchronize::~TSynchronize()
{
	if( m_pServerObj == 0 )	return;
	::LeaveCriticalSection( &m_pServerObj->m_CS );
}