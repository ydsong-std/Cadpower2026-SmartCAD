#ifndef __ELEVATIONSYMBOLDRAW__H__INCLUDED
#define __ELEVATIONSYMBOLDRAW__H__INCLUDED

typedef struct tagElevSymbolCfg {
	short type;
	short scale;
	short height;
	TCHAR style[20];  
	BOOL fill;
	short diameter;
	TCHAR symlay[10];  
	short symcol;
	TCHAR txtlay[10];  
	short txtcol;
} ElevSymbolCfg;
ElevSymbolCfg esdcfg;

void ElevationSymbolDrawRun(void);

#endif // __ELEVATIONSYMBOLDRAW__H__INCLUDED