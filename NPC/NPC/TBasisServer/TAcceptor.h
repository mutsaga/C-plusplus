#pragma once
#include "TServerStd.h"
#include "TThread.h"
#include "TSocket.h"

class TAcceptor : public TThread
{
private:
	TSocket		m_Socket;
	static	bool	m_bThreadLoop;
public:
	bool			Init();
	bool			Run();
	bool			Release();

	bool			SetAcceptor(TString strAddress, int iPort );
public:
	TAcceptor(void);
	virtual ~TAcceptor(void);
};
