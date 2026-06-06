#ifndef __DRAGENTITY_H__
#define __DRAGENTITY_H__

#pragma once

#include <adslib.h>

#define NORMAL_CURSOR  0
#define NO_CROSSHAIR   1
#define SELECT_CURSOR  2

#define DRAG_MOVE     1
#define DRAG_SCALE    2
#define DRAG_ROTATEX  3
#define DRAG_ROTATEY  4
#define DRAG_ROTATEZ  5

int DragEntitiesProc(const AcDbObjectIdArray& idArr,
					 ads_point basept, ads_point lastpt,
					 int cursor = NORMAL_CURSOR,
					 int mode = DRAG_MOVE);

int DragEntitiesProc(ads_name ssname,
					 ads_point basept, ads_point lastpt,
					 int cursor = NORMAL_CURSOR,
					 int mode = DRAG_MOVE);

#endif  //__DRAGENTITY_H__
