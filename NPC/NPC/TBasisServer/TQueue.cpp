#include "TQueue.h"

TQueue::TQueue()
{
}

TQueue::~TQueue()
{
	while( m_QueueList.Size() > 0 )
		m_QueueList.PopHead();
}

void TQueue::Push( TServerObj* obj )
{
	m_QueueList.PushTail( obj );
}

TServerObj* TQueue::Pop()
{
	if( m_QueueList.Size() == 0 )
		return 0;

	return m_QueueList.PopHead();
}

int TQueue::Size()
{
	return m_QueueList.Size();
}
