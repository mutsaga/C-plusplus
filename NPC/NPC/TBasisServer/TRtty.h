#pragma once
#include <stdio.h>
#include "TServerStd.h"


class TRTTypeObject;

struct TRTClass 
{	
    char				m_lpszClassName[30];
    int					m_nObjectSize;
    TRTTypeObject*		(*pfnCreateObject)();		//포인터함수??
    TRTTypeObject*		CreateObject();				
};



#define TRUNTIME_CLASS(class_name) (&class_name::class##class_name)
#define TDECLARE_DYNAMIC(class_name) static\
                    TRTClass class##class_name;
#define TIMPLEMENT_DYNAMIC(class_name) TRTClass\
                    class_name::class##class_name = {\
                    (#class_name),\
                    sizeof(class_name),\
                    class_name::CreateObject };

 

#define TDECLARE_DYNCREATE(class_name) static TRTTypeObject* CreateObject();

 

#define TIMPLEMENT_DYNCREATE(class_name) TRTTypeObject*\
                    class_name::CreateObject() {\
                    return new class_name; };




class TRTTypeObject 
{
    //TRTTypeObject는 순수 가상함수를 포함하지 않으므로
    //추상 클래스가 아니다. 하지만, 생성자가 protected로 설정되었으므로,
    //TRTTypeObject객체를 생성할 수 없다.
public:
    virtual TRTClass* GetRuntimeClass() const { return NULL; }
      //파생 클래스에서 반드시 구현할 필요가 없으므로
      //순수가상함수가 아니다.
    TDECLARE_DYNAMIC(TRTTypeObject)
      //static CRuntimeClass classCObject;
    virtual ~TRTTypeObject(){}
    TRTTypeObject(){}
};

class TRtty
{
public:
	TRtty(void);
	virtual ~TRtty(void);
};
