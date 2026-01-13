#pragma once
#include "TRoom.h"
#include <afxtempl.h>

class Character;
class TGameRoom : public TSingleton < TGameRoom >, public TRoom 
{
private:
	friend class TSingleton<TGameRoom>;
public:
	virtual	bool		Enter( CUser* user );
	virtual	void		Leave( CUser* user );

	bool		StartGame();
	bool		IsStarted(){ return m_IsStartedGame; }

private:
	bool		m_IsStartedGame;


public:

	CList	< Character*, Character* >  *m_plistEnemyCharacter;
	CList	< Character*, Character* >  *m_plistClientCharacter; //뭐가 필요 한지 정확히 몰라서 일단 둘다 포인트 추가 해 놨어요


	TGameRoom(void);
	virtual ~TGameRoom(void);
};
#define IGameRoom TGameRoom::GetInstance() 