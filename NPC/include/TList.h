#pragma once
#include "TServerObj.h"

class TList : public TServerObj
{
public:
	typedef  std::list < TServerObj* >::iterator	Position;

	virtual	void		Clear();
	virtual	Position	HeadPosition();
	virtual	bool		IsEnd( Position pos );
	virtual	int			Size();
	virtual	Position	Find( TServerObj* arg );
	virtual	void		PushHead( TServerObj* arg );
	virtual	void		PushTail( TServerObj* arg );
	virtual	TServerObj*	PopHead();
	virtual	void		PopTail();

	virtual	TServerObj*		RemoveItem( Position pos );
	virtual	TServerObj*		GetItem( Position pos );
	virtual	TServerObj*		RemoveHead();

private:
	std::list	< TServerObj* >		m_pElementList;

public:	
			TList();
	virtual	~TList();
};
