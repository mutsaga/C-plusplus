#pragma once
#include "TList.h"

class TQueue : public TServerObj
{
public:
	void		Push( TServerObj* obj );
	TServerObj*	Pop();
	int			Size();

private:
	TList		m_QueueList;

public:
	TQueue(void);
	virtual ~TQueue(void);
};
