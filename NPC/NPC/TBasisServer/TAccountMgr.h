#pragma once
#include "TServerStd.h"
#include "TString.h"


class TAccountMgr: public TSingleton < TAccountMgr >
{
private:
	friend class TSingleton<TAccountMgr>;
public:
	VerifyResult			VerifyAccount( TString account, TString password );

private:
			TAccountMgr();
	virtual	~TAccountMgr();
};
#define IAccountMgr TAccountMgr::GetInstance() 
