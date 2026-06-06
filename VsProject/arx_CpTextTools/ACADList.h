#ifndef __ACADLIST_H__2001
#define __ACADLIST_H__2001

#include <afxtempl.h>
#include <dbsymtb.h>

struct LayerRecord {
	CString Name;
	int ByLayer;
	int ByBlock;
};

extern CList<LayerRecord*, LayerRecord*> g_LayerList;
extern CStringList g_TextStyleList;

void GetLayerList(CList<LayerRecord *, LayerRecord *>& List);
void GetTextStyleList(CStringList& List);

#endif