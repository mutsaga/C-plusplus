#pragma once
#include "TServerStd.h"

class TServerObj;

class TSynchronize
{
private:
	TServerObj*		m_pServerObj;

public:
	TSynchronize( TServerObj* obj );
	virtual ~TSynchronize(void);
};
