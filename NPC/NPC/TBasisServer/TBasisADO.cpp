#include "TBasisADO.h"
#include "TServerStd.h"

#define _DB_TEST		_T("provider=sqloledb;server=KGCA17\\KGCAGAME")
#define _DB_RETEST		_T("provider=sqloledb;server=KGCA17RETEST\\KGCAGAME")
#define _DB_REMOTE		_T("provider=sqloledb;server=KGCA17REMOTE\\KGCAGAME")


TCHAR_STRING g_DB_STRING;

bool Connect( TCHAR_STRING strInform )
{
	g_DB_STRING =_DB_TEST;
	g_DB_STRING += _T(";user id=ThangServer;password=eogksalsrnr");
	CADOConnection db;
	db.Open(g_DB_STRING.c_str());
	return true;
}

long CADOConnection::Execute(LPCTSTR lpszSQL,...)
{
	_variant_t noofAffectedRecords;
	TCHAR_STRING sqlText;
	va_list	pArg;
	
	va_start(pArg, lpszSQL);

	_vstprintf(&sqlText[0], lpszSQL, pArg);
	va_end(pArg);

	GetInterfacePtr()->Execute(sqlText.c_str(),&noofAffectedRecords,-1);
	
	return noofAffectedRecords;
}

void CADORecordset::Open(ADODB::_Connection *conn,ADODB::CursorTypeEnum cursorType,ADODB::LockTypeEnum lockType,LPCTSTR lpszSQL,...)
{
	_variant_t noofAffectedRecords;
	TCHAR_STRING sqlText;

	va_list argList;
	va_start(argList, lpszSQL);
	_vstprintf( &sqlText[0],lpszSQL, argList);
	va_end(argList);

	GetInterfacePtr()->Open((LPCTSTR)sqlText.c_str(),conn,cursorType,lockType,-1);
}

void CADORecordset::Open(ADODB::_Connection *conn,OPENFOR openFor,LPCTSTR lpszSQL,...)
{
	_variant_t noofAffectedRecords;
	TCHAR_STRING sqlText;

	va_list argList;
	va_start(argList, lpszSQL);
	_vstprintf( &sqlText[0],lpszSQL, argList);
	va_end(argList);

	ADODB::CursorTypeEnum cursorType;
	ADODB::LockTypeEnum lockType;

	switch(openFor)
	{
	case QREAD:
		// 게임 서버에서 주로 사용하는 DB read access 옵션
		// MSDN says: Static cursor... provides a static copy of a set of records for you to use to find data or generate reports; always allows bookmarks and therefore allows all types of movement through the Recordset. Additions, changes, or deletions by other users will not be visible. This is the only type of cursor allowed when you open a client-side Recordset object. 
		cursorType=ADODB::adOpenStatic;
		lockType=ADODB::adLockReadOnly;
		// recordset에서 보유하는 record 값들을 client에서 저장하도록 한다.
		GetInterfacePtr()->PutCursorLocation(ADODB::adUseClient);	// snapshot type으로 record를 읽기 떄문에, 이게 빠를 것이다.
		break;
	case QFASTREAD:
		{
			// 게임 서버에서, 다수 레코드를 빨리 로딩할 때 사용하는 옵션
			// MSDN says: Static cursor... provides a static copy of a set of records for you to use to find data or generate reports; always allows bookmarks and therefore allows all types of movement through the Recordset. Additions, changes, or deletions by other users will not be visible. This is the only type of cursor allowed when you open a client-side Recordset object. 
			// thus, use adOpenStatic rather than adOpenForwardOnly.
			cursorType=ADODB::adOpenStatic;
			lockType=ADODB::adLockReadOnly;
			// recordset에서 보유하는 record 값들을 client에서 저장하도록 한다.
			GetInterfacePtr()->PutCursorLocation(ADODB::adUseClient);	// snapshot type으로 record를 읽기 떄문에, 이게 빠를 것이다.
			// cache size를 조정한다.
			long max_open_rows=GetInterfacePtr()->Properties->Item["Maximum Open Rows"];
			long cache_size;
			if(max_open_rows==0)
			{
				cache_size=defaultCacheSize;
				GetInterfacePtr()->CacheSize=cache_size;
			}
			else if(max_open_rows>=2)	// max_open_rows==1인 경우 세팅할 가치가 없다.
			{
				cache_size=min(defaultCacheSize,max_open_rows);
				GetInterfacePtr()->CacheSize=cache_size;
			}
		}
		break;
	case QRW:
	case QAPPEND:
		// 게임 서버에서 주로 사용하는 DB write access 옵션
		cursorType=ADODB::adOpenStatic;
		lockType=ADODB::adLockPessimistic;
		break;
	}
	GetInterfacePtr()->Open((LPCTSTR)sqlText.c_str(),conn,cursorType,lockType,-1);
}

CADOConnection::CADOConnection(ADODB::_Connection *conn)
{
	if(conn)
		Attach(conn,true);		// AddRef, not Attach
}

CADOConnection::CADOConnection()
{
	CreateInstance(__uuidof(ADODB::Connection));
}

CADOConnection::~CADOConnection()
{
//	Close();
}

void CADOConnection::Open(LPCTSTR pszConnStr)
{
	GetInterfacePtr()->PutProvider(_bstr_t("sqloledb"));
	GetInterfacePtr()->Open(pszConnStr,"","",-1);
}

void CADOConnection::Close()
{
	GetInterfacePtr()->Close();
}

bool CADOConnection::IsOpen()
{
	return ADODB::adStateClosed!=GetInterfacePtr()->State;
}

CADOCommand::CADOCommand(ADODB::_Command *conn)
{
	if(conn)
		Attach(conn,true);		// AddRef, not Attach
}

CADOCommand::CADOCommand()
{
	CreateInstance(__uuidof(ADODB::Command));
}


// Function name	: CADOCommand::SetParam
// Description	    : index가 가리키는 번째의 parameter 값을 설정한다.
//					PrepareSP를 호출한 후에 사용할 수 있다.
// Return type		: void 
// Argument         : int index.. 몇번째 parameter의 값을 설정할 것인가? 
//					0은 stored procedure의 return value를, 나머지 parameter는 1-based index이다.
// Argument         : const _variant_t &value.. 설정할 paramter 값
void CADOCommand::SetParam(int index, const _variant_t &value)
{
	GetInterfacePtr()->Parameters->Item[(long)index]->PutValue(value);
}


// Function name	: CADOCommand::GetParam
// Description	    : index가 가리키는 번째의 paramter 값을 구한다.
//					PrepareSP를 호출한 후에 사용할 수 있다.
// Return type		: _variant_t .. 리턴되는 parameter 값.
// Argument         : int index.. 몇번째 parameter의 값을 구할 것인가? 
//					0은 stored procedure의 return value를, 나머지 parameter는 1-based index이다.
_variant_t CADOCommand::GetParam(int index)
{
	return GetInterfacePtr()->Parameters->GetItem((long)index)->GetValue();
}


// Function name	: CADOCommand::ExecuteSP
// Description	    : PrepareSP에 지정되었던 stored procedure를 실행한다.
// Return type		: ADODB::_RecordsetPtr .. stored procedure를 실행하고 리턴된 recordset
// Argument         : long *recordsAffected.. stored procedure에 의해 영향받은 record의 갯수
ADODB::_RecordsetPtr CADOCommand::ExecuteSP(long *recordsAffected)
{
	_variant_t ra2=0L;
	ADODB::_RecordsetPtr ret=GetInterfacePtr()->Execute(&ra2,NULL,ADODB::adCmdStoredProc);
	if(recordsAffected)
		*recordsAffected=ra2;
	return ret;
}

// Function name	: CADOCommand::PrepareSP
// Description	    : stored procedure를 호출할 준비를 한다.
//					즉, ADO Connection, stored procedure name, inout argument 준비를 한다.
// Return type		: void 
// Argument         : ADODB::_Connection* connection
// Argument         : LPCTSTR storedProcName
void CADOCommand::PrepareSP(ADODB::_Connection* connection,LPCTSTR storedProcName)
{
	GetInterfacePtr()->ActiveConnection=connection;
	GetInterfacePtr()->CommandText=storedProcName;
	GetInterfacePtr()->CommandType=ADODB::adCmdStoredProc;
}

ADODB::_ParameterPtr CADOCommand::AppendParameter(LPCTSTR paramName, 
										 ADODB::DataTypeEnum paramType,
										 long paramDataLength,
										 ADODB::ParameterDirectionEnum paramDirection)
{	
	ADODB::_ParameterPtr ret;
	ret=GetInterfacePtr()->CreateParameter(paramName, paramType, paramDirection, paramDataLength, _variant_t() );
	GetInterfacePtr()->Parameters->Append(ret);
	return ret;
}

ADODB::_ParameterPtr CADOCommand::AppendParameter(LPCTSTR paramName, 
										 ADODB::DataTypeEnum paramType,
										 long paramDataLength,
										 ADODB::ParameterDirectionEnum paramDirection, 
										 const _variant_t &defaultValue)
{	
	ADODB::_ParameterPtr ret;
	ret=AppendParameter(paramName,paramType,paramDataLength,paramDirection);
	ret->Value=defaultValue;
	return ret;
}

