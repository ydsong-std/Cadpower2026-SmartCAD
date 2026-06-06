#ifndef _ACDOCREACTOR_H_
#define _ACDOCREACTOR_H_
/////////////////////////////////////////////////////////////////////////
// The Document Reactor ...
// Subscribe to all of the document reactors the example simply monitors
// and reports when any of the following document reactors are fired.
/////////////////////////////////////////////////////////////////////////



// Simple AcEd reactor declaration. Notify when a save is complete.
// This is the typical method to look when a documents name might have changed
class AsdkEditorReactor : public AcEditorReactor
{
public:
	virtual void saveComplete (AcDbDatabase*, const TCHAR* pActualName);
};




#endif