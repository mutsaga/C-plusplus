#pragma once
#include "TList.h"
#include "TPacket.h"

class TUser;
class TRoom : public TServerObj
{
public:
	virtual	bool		Enter( TUser* user ) = 0;
	virtual	void		Leave( TUser* user ) = 0;
	virtual	void		SendUserList( TUser* user );

	int			GetRoomNo(){ return m_iRoomNo; }
	TString		GetTitle(){ return m_strTitle; }
	void		GetUserCount( int* cur, int* max );

	bool		AddUser( TUser* user );
	void		DeleteUser( TUser* user );
	void		Broadcast( TPacket& packet, TUser* except = 0, bool ttcp = false );

protected:
	int			m_iRoomNo;		//방 번호
	TString		m_strTitle;		//방 제목
	int			m_iLimiteCount;	//제한 인원수
	TUser*		m_pMasterUser;	//방장
	TList		m_pListUser;	//방안 유져목록

protected:
	TRoom( int no, TString& t, int lc );
	virtual ~TRoom(void);
};
