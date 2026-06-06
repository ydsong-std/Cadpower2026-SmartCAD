#ifndef __LINESYMBOLDRAW__H__INCLUDED
#define __LINESYMBOLDRAW__H__INCLUDED

typedef struct tagLineSymbolCfg {
	short type;
	ads_real scale;
	short dist_a;
	short dist_b;
	short dist_c;
	short dist_d;
	TCHAR symlay[10];   
	short symcol;
} LineSymbolCfg;
LineSymbolCfg lsdcfg;

void LineSymbolDrawRun(void);

#endif // __LINESYMBOLDRAW__H__INCLUDED