#ifndef __ENTITY_CHECK_H
#define __ENTITY_CHECK_H

#include "dbents.h"

BOOL isArc(ads_name ename);
BOOL isArc(AcDbObjectId objId);
BOOL isLine(ads_name ename);
BOOL isLine(AcDbObjectId objId);

#endif