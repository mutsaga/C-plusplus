#include "TAccountMgr.h"
#include "TAdo.h"

TAccountMgr::TAccountMgr()
{
	 
}

TAccountMgr::~TAccountMgr()
{
}

VerifyResult TAccountMgr::VerifyAccount( TString account, TString password )
{
	TAdoTable tbl;
	char ErrStr[200]= {0,};
	if(!IAdo.Execute("select AccountName, AccountPassword from KGCAGAME order by AccountName, AccountPassword",tbl))
	{
		IAdo.GetErrorErrStr(ErrStr);		
	}
	char SetID[100]={0,};
//	int  iIndex;
	if(!tbl.ISEOF())
		tbl.MoveFirst();
	
	while(!tbl.ISEOF())
	{
		if(tbl.Get("AccountName",SetID))
		{			
		}
		else
		{
			tbl.GetErrorErrStr(ErrStr);
			return VR_InvalidPassword;
		}
		if(tbl.Get("AccountPassword",SetID))
		{
			return VR_Success;
		}
		else
		{
			tbl.GetErrorErrStr(ErrStr);
			return VR_InvalidPassword;
		}
		tbl.MoveNext();
	}
	return VR_InvalidPassword;
}
