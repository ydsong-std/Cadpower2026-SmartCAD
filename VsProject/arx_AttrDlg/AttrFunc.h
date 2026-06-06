#ifndef _ATTR_FUNC_H_
#define _ATTR_FUNC_H_

#include "AttrData.h"

bool RetrieveAttribute(AcDbObjectId idBlkRef, CMapStringToAttrData& map, bool& bInRef);
bool AddAttribute(AcDbObjectId idBlkRef, const CMapStringToAttrData& map);
bool ModifyAttribute(AcDbObjectId idBlkRef, const CMapStringToAttrData& map);
bool SetAttDef(AcDbObjectId idBlkDef, const CMapStringToString& map);

#endif // _ATTR_FUNC_H_