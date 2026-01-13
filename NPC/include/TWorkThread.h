#pragma once
#include "TThread.h"
#include "TException.h"

/*
 IOCP에서만 사용하는 전용쓰래드 객체를 생성토록 하기 위해서
 생성자가 Private선언 되어 있으며 TBasisIOCP는 friend 클래스로 되어 있기 때문에 생성 가능함. 
*/
class TWorkThread : public TThread
{
private:
	friend class TBasisIOCP;
	static	bool	m_bThreadLoop;
public:
	bool			Init();
	bool			Run();
	bool			Release();
private:
	TWorkThread(void);
	virtual ~TWorkThread(void);
};
