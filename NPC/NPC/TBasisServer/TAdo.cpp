#include "TAdo.h"


void TAdo::ErrorHandler(_com_error &e, char* ErrStr)
{
  
	sprintf(ErrStr,"Error:\n");
	sprintf(ErrStr,"%sCode = %08lx\n",ErrStr ,e.Error());
	sprintf(ErrStr,"%sCode meaning = %s\n", ErrStr, (char*) e.ErrorMessage());
	sprintf(ErrStr,"%sSource = %s\n", ErrStr, (char*) e.Source());
	sprintf(ErrStr,"%sDescription = %s",ErrStr, (char*) e.Description());
}

void TAdo::GetErrorErrStr(char* ErrStr)
{
	sprintf(ErrStr,"%s",m_ErrStr);
}



bool TAdo::Open(char* UserName, char* Pwd,char* CnnStr)
{
	//cnn->Open(strCnn,"sa","sa",NULL);
	try
	{
		HRESULT hr;
		hr    = m_lpConnection.CreateInstance( __uuidof( ADODB::Connection ) );
		if( CnnStr == NULL )
		{
			m_lpConnection->Open(m_strConnect, UserName, Pwd, NULL);
		}
		else
		{
			m_lpConnection->Open(CnnStr, UserName, Pwd, NULL);
		}
	}
	
	CATCHERROR(m_lpConnection,0)

	sprintf(m_ErrStr,"Success");
	return 1;
}

bool TAdo::OpenTbl(int Mode, char* CmdStr, TAdoTable &Tbl)
{
	if(m_lpConnection==NULL)
	{
		Tbl.m_lpRecordSet=NULL;
		sprintf(m_ErrStr,"Invalid Connection");
		return 0;
	}
	LP_RECORD_SET t_Rec=NULL;
	try
	{
		//t_Rec->putref_ActiveConnection(m_lpConnection);
		//vtMissing<<-->>_variant_t((IDispatch *) m_lpConnection, true)
		t_Rec.CreateInstance( __uuidof( ADODB::Recordset ) );
		t_Rec->Open(CmdStr,_variant_t((IDispatch *) m_lpConnection, true),ADODB::adOpenStatic,ADODB::adLockOptimistic,Mode);
	}
	
	CATCHERROR(Tbl.m_lpRecordSet,0)

	Tbl.m_lpRecordSet=t_Rec;
	sprintf(m_ErrStr,"Success");
	return 1;
}

bool TAdo::Execute(char* CmdStr)
{
	try
	{
		m_lpConnection->Execute(CmdStr,NULL,1);
	}
	catch(_com_error &e)
	{
		ErrorHandler(e,m_ErrStr);
		return 0;
	}
	sprintf(m_ErrStr,"Success");
	return 1;
}

bool TAdo::Execute(char* CmdStr, TAdoTable& Tbl)
{
	LP_RECORD_SET t_Rec=NULL;
	try
	{
		t_Rec=m_lpConnection->Execute(CmdStr,NULL,1);
	}

	CATCHERROR(Tbl.m_lpRecordSet,0)

	sprintf(m_ErrStr,"Success");
	Tbl.m_lpRecordSet=t_Rec;
	sprintf(m_ErrStr,"Success");
	return 1;
}
void TAdo::SetConnectSring( char* pstrConnect )
{
	memset( m_strConnect, 0, sizeof(char) * 200);
	strcpy( m_strConnect, pstrConnect );
}

bool TAdo::Init()
{
	::CoInitialize(NULL);		
	return true;
}
bool TAdo::Release()
{
	::CoUninitialize();	
	return true;
}
TAdo::TAdo()
{
	m_lpConnection=NULL;
	memset( m_strConnect, 0, sizeof(char) * 200);
	sprintf(m_ErrStr,"LNULL POINTER");
	strcpy( m_strConnect, "Provider=SQLOLEDB.1;Persist Security Info=False;User ID=sa;Data Source=server.kgcaschool.co.kr");
}

TAdo::~TAdo()
{
	::CoUninitialize();	
}