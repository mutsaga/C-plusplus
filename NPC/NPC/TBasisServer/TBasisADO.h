#pragma once

#include "TServerStd.h"

#pragma warning(push)
#pragma warning(disable:4146)

// 만약, 아래 구문이 에러가 나는 경우, DevStudio의 Tools|Option 항목을 선택해서, Include Directory 목록에
// msado15.dll이 있는 폴더, 가령 c:\program files\common files\system\ado를 추가할 것.
#import "C:\Program files\Common Files\System\Ado\msado15.dll" rename("EOF","adoEOF")

#pragma warning(pop)

enum OPENFOR { QREAD, QFASTREAD, QRW, QAPPEND };



class CADOConnection:public ADODB::_ConnectionPtr
{
public:
	CADOConnection(ADODB::_Connection *conn);
	CADOConnection();
	~CADOConnection();
	bool Connect( TCHAR_STRING strInform );
	void Open(LPCTSTR pszConnStr);
	void Close();
	bool IsOpen();
	long Execute(LPCTSTR lpszSQL,...);
};

class CADORecordset:public ADODB::_RecordsetPtr
{
public:
	inline CADORecordset()
	{
		CreateInstance(__uuidof(ADODB::Recordset));
	}
	
	inline CADORecordset(ADODB::_Recordset *rc)
	{
		if(rc)
		{
			Attach(rc,true); // AddRef, not Attach
		}
	}
	inline ~CADORecordset()
	{
//		Close();
	}
	
	void Open(ADODB::_Connection *conn,OPENFOR openFor,LPCTSTR lpszSQL,...);
	void Open(ADODB::_Connection *conn,ADODB::CursorTypeEnum cursorType,ADODB::LockTypeEnum lockType,LPCTSTR lpszSQL,...);
	
	inline _variant_t GetFieldValue(LPCTSTR pszFieldName)
	{
		return GetInterfacePtr()->GetCollect(pszFieldName);
	}
	inline void SetFieldValue(LPCTSTR pszFieldName,const _variant_t &value)
	{
		GetInterfacePtr()->PutCollect(pszFieldName,value);
	}

	__declspec(property(get=GetFieldValue,put=SetFieldValue)) _variant_t fvs[];

	inline void Close()
	{
		GetInterfacePtr()->Close();
	}
	inline bool IsEOF()
	{
		return GetInterfacePtr()->adoEOF?true:false;
	}
	inline void Update()
	{
		GetInterfacePtr()->Update();
	}
	inline void AddNew()
	{
		GetInterfacePtr()->AddNew();
	}
	inline void Delete()
	{
		GetInterfacePtr()->Delete(ADODB::adAffectCurrent);
	}
	
	enum { defaultCacheSize=100 };
};

// ADO Command object를 wrapping한 클래스이다.
//
// 이것으로 stored procedure를 호출하는 방법은 다음과 같다.
// 1. PrepareSP로 호출할 stored procedure, active connection을 설정한다.
// 2. Parameters 멤버로 입력 아규먼트를 설정한다.
// 3. ExecuteSP로 준비된 stored procedure를 호출한다.
// 4. Parameters 멤버로 출력 아규먼트를 구한다.
// 예제는 다음과 같다.
//	CADOConnection db;
//	db.Open("SERVER=server4;DATABASE=baehj;trusted_connection=yes");
//	CADOCommand co;
//	co.PrepareSP(db,"sp_sum");
//	co.Parameters[1]=1L;
//	co.Parameters[2]=2L;
//	co.ExecuteSP();
//	long x=co.Parameters[3];
class CADOCommand:public ADODB::_CommandPtr
{
public:
	CADOCommand(ADODB::_Command *conn);
	CADOCommand();

	void PrepareSP(ADODB::_Connection* connection,LPCTSTR storedProcName);
	ADODB::_RecordsetPtr ExecuteSP(long *recordsAffected=NULL);

	_variant_t GetParam(int index);
	void SetParam(int index,const _variant_t &value);
	__declspec(property(get=GetParam,put=SetParam)) _variant_t Parameters[];

	ADODB::_ParameterPtr AppendParameter(LPCTSTR paramName, ADODB::DataTypeEnum paramType,long paramDataLength,ADODB::ParameterDirectionEnum paramDirection,const _variant_t &defaultValue);
	ADODB::_ParameterPtr AppendParameter(LPCTSTR paramName, ADODB::DataTypeEnum paramType,long paramDataLength,ADODB::ParameterDirectionEnum paramDirection);
};