#pragma once
#include "TRtty.h"
#include "TSynchronize.h"

class TServerObj : public TRTTypeObject
{
private:
	friend TSynchronize;
	CRITICAL_SECTION			m_CS;
public:
	bool	Equals( TServerObj* obj );
public:
	TServerObj(void);
	virtual ~TServerObj(void);
};
