//////////////////////////////////////////////////////////////
// Dimension Point List Buffer
// 작성일 : 1998/10/16
// 작성자 : 건캐드 기술연구소 안창근
//////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dimplist.h"


CList<struct PDE_LIST*, struct PDE_LIST*> PTL;

POSITION MoveList(int index)
{
	POSITION POS = PTL.GetHeadPosition();
	if (index < 0) return NULL;
	while (index) {
		if (POS) PTL.GetNext(POS);
		index--;
	}
	return POS;
}

void SwapList(int index1, int index2)
{
	POSITION POS1, POS2, InsPOS1, InsPOS2;
	PDE_LIST *PDEL1=NULL, *PDEL2=NULL;
	if (index1 == index2) return;
	if (index1 < 0 || index2 < 0) return;
	
	InsPOS1 = POS1 = MoveList(index1);
	InsPOS2 = POS2 = MoveList(index2);
	
	if (POS1) PDEL1 = PTL.GetNext(POS1);
	else return;
	if (POS2) PDEL2 = PTL.GetNext(POS2);
	else return;
	
	PTL.SetAt(InsPOS1, PDEL2);
	PTL.SetAt(InsPOS2, PDEL1);
}

PDE_LIST* GetList(POSITION &POS)
{
	PDE_LIST *PDEL=NULL;
	if (POS) PDEL = (PDE_LIST *)PTL.GetNext(POS);
	return PDEL;
}

void SortList()
{
	int count = PTL.GetCount();
	if (count<1) return;
	//////////////////////////////////////////
	PDE_LIST *PDEL1=NULL, *PDEL2=NULL, *PDEL=NULL; //Temp List
	POSITION POS1, POS2;
	/////////////////////////////////////////점들의 정렬....
	int s=0, i=0, j=0;
	double min;
	for(i = 0;i < count-1;i++) {
		POS1 = MoveList(i);
		if (!POS1) return; //Error
		s = i;
		PDEL1 = PTL.GetNext(POS1);
		min = PDEL1->dist;
		for(j = i+1;j < count;j++) {
			POS2 = MoveList(j);
			PDEL2 = PTL.GetNext(POS2);
			if(min > PDEL2->dist){
				min = PDEL2->dist;
				s = j;
			}
		}
		SwapList(i, s);
    }
	/////////////////////////////////////
}