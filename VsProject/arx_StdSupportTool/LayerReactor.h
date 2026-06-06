#ifndef __STDLAYERREACTOR_H__
#define __STDLAYERREACTOR_H__

#include "aced.h"


class CStdLayerReactor : public AcDbDatabaseReactor 
{
public:

    virtual void objectAppended(const AcDbDatabase* dwg, 
		const AcDbObject* dbObj);

    virtual void objectModified(const AcDbDatabase* dwg,
        const AcDbObject* dbObj);

    virtual void objectErased(const AcDbDatabase* dwg,
        const AcDbObject* dbObj, Adesk::Boolean pErased);
 
    //virtual void objectUnAppended(const AcDbDatabase* dwg, 
	//	const AcDbObject* dbObj);

    //virtual void objectReAppended(const AcDbDatabase* dwg,
	//	const AcDbObject* dbObj);

    //virtual void objectOpenedForModify(const AcDbDatabase* dwg,
	//	const AcDbObject* dbObj);
    
	virtual void headerSysVarChanged(const AcDbDatabase* dwg, 
		const TCHAR* name, Adesk::Boolean bSuccess);
};


#endif //__STDLAYERREACTOR_H__
