#ifndef __CMDREACTOR_H_19981224
#define __CMDREACTOR_H_19981224

#include "aced.h"
// This reactor implements only the Command related notification 
// reactions from AcEditorReactor.
//
class CCmdReactor : public AcEditorReactor 
{
public:
	virtual void commandWillStart(const TCHAR *pCmdStr); 
	virtual void lispWillStart(const TCHAR *pCmdStr); 
	virtual void commandEnded(const TCHAR * cmdStr); 
	virtual void commandCancelled (const TCHAR * cmdStr); 

	virtual void unknownCommand  (const TCHAR* cmdStr, AcDbVoidPtrArray *al); // added by lado     
};

#endif