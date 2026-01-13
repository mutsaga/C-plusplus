#pragma once
#include "TServerStd.h"
#include "TWorkThread.h"

class TBasisIOCP: public TSingleton < TBasisIOCP >
{
private:
	friend class TSingleton<TBasisIOCP>;
private:
	HANDLE					m_hIOCP;
	TWorkThread*			m_pWorkerThread[WORKER_THREAD_COUNT];

public:
	bool			Init();
	bool			Run();
	bool			Release();
	HANDLE			GetWorkerIOCPHandle();
	bool			AddHandleToIOCP( HANDLE handle, DWORD keyValue );
public:
	TBasisIOCP(void);
	virtual ~TBasisIOCP(void);
};
#define IBasisIOCP TBasisIOCP::GetInstance() 