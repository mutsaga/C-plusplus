#pragma once
#include "TServerObj.h"

class TThread : public TServerObj
{
private:
	static	DWORD	WINAPI	HandleRunner( LPVOID parameter );
	bool				m_bStarted;
	DWORD			m_dwThredID;

protected:
	HANDLE				m_hThread;

public:
	virtual	bool		Run()	
	{
		return 1;
	}
	void				CreateThread();

public:
	TThread(void);
	virtual ~TThread(void);
};
