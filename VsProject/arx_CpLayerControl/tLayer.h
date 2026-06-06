#ifndef __TLAYER
#define __TLAYER

typedef struct t_layer {
	CString Code;
	CString Title;
	CString Name;
	CString NameFrom;
	CString LineType;
	int		Color;
} tLAYER;

typedef struct t_linetype {
	CString name;
} tLINETYPE;

#endif