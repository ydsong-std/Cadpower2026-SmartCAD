#ifndef _WALL_OPEN_DATA_H_
#define _WALL_OPEN_DATA_H_

typedef struct tagWALLOPENDATA {
	enum opentype { OTNONE=0, OTDOOR, OTWINDOW, OTELEVATOR } eType;
	TCHAR szClass[64]; 
	double dWidth;
	double dOpening;
} WALLOPENDATA;

#endif // _WALL_OPEN_DATA_H_