#ifndef __DIMPLIST_H_19981016
#define __DIMPLIST_H_19981016

#include <afxtempl.h>

struct PDE_LIST {
	ads_point pt;
	ads_real  dist;
};

extern CList<struct PDE_LIST*, struct PDE_LIST*> PTL;

void SwapList(int index1, int index2);
POSITION MoveList(int index);
PDE_LIST* GetList(POSITION &POS);
void SortList();

#endif