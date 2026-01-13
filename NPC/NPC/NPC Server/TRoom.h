#pragma once
#include "TList.h"
#include "TPacket.h"

class CUser;
class TRoom : public TServerObj
{
public:
	virtual	bool		Enter( CUser* user ) = 0;
	virtual	void		Leave( CUser* user ) = 0;
	virtual	void		SendCUserList( CUser* user );

	int			GetRoomNo(){ return m_iRoomNo; }
	TString		GetTitle(){ return m_strTitle; }
	void		GeCUserCount( int* cur, int* max );

	bool		AddCUser( CUser* user );
	void		DeleteCUser( CUser* user );
	void		Broadcast( TPacket& packet, CUser* except = 0, bool ttcp = false );

//protected:
	int			m_iRoomNo;
	TString		m_strTitle;
	int			m_iLimiteCount;
	CUser*		m_pMasterCUser;
	TList		m_pLisCUser;



protected:
	TRoom( int no, TString& t, int lc );
	virtual ~TRoom(void);
};
