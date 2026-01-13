#pragma once
#include "TAdoTable.h"

class TAdo : public TSingleton < TAdo >
{
private:
	friend class TSingleton<TAdo>;
	TAdoTable				m_AdoTable;
public:
	LP_CONNECTION			m_lpConnection;
	LP_RECORD_SET			m_lpRecordSet;
	char					m_ErrStr[500];
	char					m_strConnect[200];
public:
	bool				Init();
	bool				Release();

public:
	void SetConnectSring( char* pstrConnect );	
	bool Open(char* UserName, char* Pwd,char* CnnStr);
	bool OpenTbl(int Mode, char* CmdStr, TAdoTable& Tbl);
	bool Execute(char* CmdStr);
	bool Execute(char* CmdStr, TAdoTable& Tbl);
	void GetErrorErrStr(char* ErrStr);
	void ErrorHandler(_com_error &e, char* ErrStr);

public:
	TAdo(void);
	virtual ~TAdo(void);
};
#define IAdo TAdo::GetInstance() 