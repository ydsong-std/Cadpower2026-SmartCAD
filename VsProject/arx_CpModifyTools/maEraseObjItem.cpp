// maEraseObjItem.cpp: implementation of the maEraseObjItem class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maEraseObjItem.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maEraseObjItem::maEraseObjItem()
{

}

maEraseObjItem::~maEraseObjItem()
{
	while(!m_eraseObjIdArr.isEmpty())	// modofied by iknow
		m_eraseObjIdArr.removeFirst();
//	if(!m_eraseObjIdArr.isEmpty())
//	{
//		m_eraseObjIdArr.removeSubArray(0, m_eraseObjIdArr.length());
//	}
}
