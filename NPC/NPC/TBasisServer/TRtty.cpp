#include "TRtty.h"

//함수 포인터를 이용하여 간접적으로 함수를 호출한다.
TRTTypeObject* TRTClass::CreateObject() {  return (*pfnCreateObject)();}
//CRuntimeClass::CreateObject()
TRTClass TRTTypeObject::classTRTTypeObject={  "TRTTypeObject",sizeof(TRTTypeObject),NULL};


TRtty::TRtty(void)
{
}

TRtty::~TRtty(void)
{
}
