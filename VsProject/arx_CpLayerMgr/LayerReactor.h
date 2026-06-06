#ifndef __LAYERREACTOR_H__
#define __LAYERREACTOR_H__

#include "aced.h"


class CLayerReactor : public AcDbDatabaseReactor
{
public:

    virtual void objectAppended(const AcDbDatabase* dwg, 
		const AcDbObject* dbObj);

    virtual void objectModified(const AcDbDatabase* dwg,
        const AcDbObject* dbObj);

    virtual void objectErased(const AcDbDatabase* dwg,
        const AcDbObject* dbObj, Adesk::Boolean pErased);

	virtual void headerSysVarChanged(const AcDbDatabase* dwg, 
		const TCHAR* name, Adesk::Boolean bSuccess);	
};


#endif //__LAYERREACTOR_H__
