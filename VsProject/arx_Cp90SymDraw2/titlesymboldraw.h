#ifndef __TITLESYMBOLDRAW__H__INCLUDED
#define __TITLESYMBOLDRAW__H__INCLUDED

typedef struct tagTitleSymbolCfg {
	short type;
	short scale;
	short height;
	TCHAR style[20];  
	short diameter;
	TCHAR code[5];  
	short no;
	TCHAR title[50];  
	TCHAR symlay[20];  
	short symcol;
	TCHAR txtlay[20];  
	short txtcol;
} TitleSymbolCfg;
TitleSymbolCfg titcfg;

void TitleSymbolDrawRun(void);

#endif // __TITLESYMBOLDRAW__H__INCLUDED