#ifndef __IS_ENTITY_LAYER_H_2000
#define __IS_ENTITY_LAYER_H_2000

#include "dbmain.h"
#include "dbid.h"
#include "acdb.h"

BOOL isFinLayer(AcDbObjectId objId);
BOOL isFinLayer(ads_name& ename);

BOOL isWalLayer(AcDbObjectId objId);
BOOL isWalLayer(ads_name& ename);

BOOL isColLayer(AcDbObjectId objId);
BOOL isColLayer(ads_name& ename);

#endif