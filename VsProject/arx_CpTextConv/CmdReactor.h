#ifndef __CMDREACTOR_H_19981224
#define __CMDREACTOR_H_19981224

#include "aced.h"
// This reactor implements only the Command related notification 
// reactions from AcEditorReactor.
//
//unknownCommand는 하나만 설정해야 작동한다.
//다른 함수를 virtual로 같이 선언하면 동작하지 않는다.
class CCmdReactor : public AcEditorReactor 
{
public:
	virtual void dwgFileOpened(AcDbDatabase* pDwg, const TCHAR* fileName);

private:
	BOOL FindNonExistTextStyle();
	BOOL FindFontFile(TCHAR *FontName);

};

#endif
