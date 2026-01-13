// TSessionSvr.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.

#include "stdafx.h"
#include "ServerSocket.h"
#include "TBasisIOCP.h"
#include "TThreadMgr.h"
#include "TSessionMgr.h"
#include "TAdo.h"
#include "User.h"

bool TSessionSvr::Init()
{
	ISessionMgr.Create(TRUNTIME_CLASS(CUser));
	if( !IBasisIOCP.Init() || !m_Acceptor.Init() )	return false;
	if( !IAdo.Init() )	return false;
	return true;
}
bool TSessionSvr::SetSessionSvr()
{	
	if( !m_Acceptor.SetAcceptor( _T("127.0.0.1"), 9990 ) )	return false;
	//if( !IAdo.Open("sa","kgca", NULL) ) return false;
	return true;
}
bool TSessionSvr::Run()
{
	IThreadMgr.Join();
	return true;
}
bool TSessionSvr::Release()
{
	if( !IAdo.Release() )				return 1;
	return true;
}

TSessionSvr::TSessionSvr(void)
{
}

TSessionSvr::~TSessionSvr(void)
{
}


//int _tmain(int argc, _TCHAR* argv[])
//{
//if( !ISessionSvr.Init() )			return 1;				//
//if( !ISessionSvr.SetSessionSvr() )	return 1;
//if( !ISessionSvr.Run() )			return 1;
//
//ISessionSvr.Release();	
//return 0;
//}
