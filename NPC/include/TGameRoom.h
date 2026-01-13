#pragma once
#include "TRoom.h"

class TGameRoom : public TSingleton < TGameRoom >, public TRoom 
{
private:
	friend class TSingleton<TGameRoom>;
public:
	virtual	bool		Enter( TUser* user );
	virtual	void		Leave( TUser* user );

	bool		StartGame();
	bool		IsStarted(){ return m_IsStartedGame; }

private:
	bool		m_IsStartedGame;

public:
	TGameRoom(void);
	virtual ~TGameRoom(void);
};
#define IGameRoom TGameRoom::GetInstance() 