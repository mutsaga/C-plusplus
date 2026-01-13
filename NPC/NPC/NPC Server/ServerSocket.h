#pragma once
#include "TServerStd.h"
#include "TAcceptor.h"
#include "TPacket.h"

class TSessionSvr : public TSingleton < TSessionSvr >
{
private:
	friend class TSingleton<TSessionSvr>;
public:
	TAcceptor	m_Acceptor;
	
public:
	bool			Init();
	bool			Run();
	bool			Release();

	bool			SetSessionSvr();
public:
	TSessionSvr(void);
	virtual ~TSessionSvr(void);
};
#define ISessionSvr TSessionSvr::GetInstance() 