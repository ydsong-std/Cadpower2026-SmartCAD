#ifndef __STRUCTUREMARKDRAW__H__INCLUDED
#define __STRUCTUREMARKDRAW__H__INCLUDED

typedef struct tagStructMarkCfg {
	short image;
	short scale;
	short height;
	TCHAR style[20];  
	BOOL group;
	TCHAR symlay[10];  
	short symcol;
	TCHAR txtlay[10];  
	short txtcol;
	short type;
} StructMarkCfg;
StructMarkCfg smscfg;

void StructureMarkDrawRun(void);

#endif // __STRUCTUREMARKDRAW__H__INCLUDED