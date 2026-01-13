#pragma once
#include "TServerStd.h"

class TThreadMgr: public TSingleton < TThreadMgr >
{
private:
	friend class TSingleton<TThreadMgr>;
public:
	void			Join();
	HANDLE			Create( LPTHREAD_START_ROUTINE startAddress, LPVOID parameter, DWORD* identifier );

private:
	HANDLE_LIST  	m_hThreadList;	
public:
	TThreadMgr(void);
	virtual ~TThreadMgr(void);
};
#define IThreadMgr TThreadMgr::GetInstance() 