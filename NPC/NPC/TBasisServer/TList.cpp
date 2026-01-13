#include "TList.h"

TList::TList()
{
	HeadPosition();
}

TList::~TList()
{
	Clear();
}

void TList::Clear()
{
	m_pElementList.clear();
}

TList::Position TList::HeadPosition()
{
	return m_pElementList.begin();
}

bool TList::IsEnd( Position pos )
{
	if( pos == m_pElementList.end() )
		return true;
	return false;
}

int TList::Size()
{
	return m_pElementList.size();
}

TList::Position TList::Find( TServerObj* arg )
{
	Position pos = HeadPosition();

	while( !IsEnd( pos ) )
	{
		if( GetItem( pos ) == arg )
			return pos;
		pos++;
	}

	return m_pElementList.end();
}

void TList::PushHead( TServerObj* arg )
{
	m_pElementList.push_front( arg );
}

void TList::PushTail( TServerObj* arg )
{
	m_pElementList.push_back( arg );
}

TServerObj* TList::PopHead()
{
	TServerObj* returnValue;
	if( Size() == 0 )	return 0;
	returnValue = GetItem( HeadPosition() );
	m_pElementList.pop_front();
	return returnValue;
}

void TList::PopTail()
{
	if( Size() == 0 )	return;
	m_pElementList.pop_back();
}

TServerObj* TList::RemoveItem( Position pos )
{
	TServerObj* item = 0;
	if( IsEnd( pos ) )		return 0;
	item = GetItem( pos );
	m_pElementList.erase( pos );
	return item;
}

TServerObj* TList::GetItem( Position pos )
{
	return *pos;
}

TServerObj* TList::RemoveHead()
{
	return RemoveItem( HeadPosition() );
}