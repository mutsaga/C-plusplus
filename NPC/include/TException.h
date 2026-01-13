#pragma once
#include "TServerStd.h"
#include "TString.h"

class TException
{
public:
	TString		m_strMessage;
	void				Err_Quit(TString strMessage);
	void				Err_Display(TString strMessage);
public:
	TException();
	TException(TString strMessage);
	virtual ~TException(void);
};
class TSocketErrorException : public TException
{
};
class TInvalidPacketException : public TServerObj
{
};
class TSessionAbortException : public TException
{
public:
			TSessionAbortException( LPCTSTR message = 0 );			
			TSessionAbortException( TString strMessage );
	virtual	~TSessionAbortException();
};