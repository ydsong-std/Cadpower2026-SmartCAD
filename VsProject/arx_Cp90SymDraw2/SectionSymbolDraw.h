#ifndef __SECTIONSYMBOLDRAW__H__INCLUDED
#define __SECTIONSYMBOLDRAW__H__INCLUDED

typedef struct tagSecSymbolCfg {
	short type;
	short scale;
	short height;
	TCHAR style[20];  
	short secnum;
	TCHAR seccode[10];  
	TCHAR secno[10];  
	TCHAR symlay[10];  
	short symcol;
	TCHAR txtlay[10];  
	short txtcol;
} SecSymbolCfg;
SecSymbolCfg ssdcfg;

void SectionSymbolDrawRun(void);

#endif // __SECTIONSYMBOLDRAW__H__INCLUDED