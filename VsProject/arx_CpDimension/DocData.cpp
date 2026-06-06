#include "StdAfx.h"

// The one and only document manager object
// You can use the DocVars object to retrieve
// document specific data throughout your application


//AsdkDataManager<CDocData> DocVars;	//-- by iknow... 2003.06.03 --//

//
// Implementation of the document data class.
//


CDocData::CDocData()/* : m_ArcDimReactor(NULL)*/
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_DATA_INIT(CDocData)
	//}}AFX_ARX_DATA_INIT

	// TODO: add your own initialization.

}

CDocData::~CDocData()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_DATA_DEL(CDocData)
	//}}AFX_ARX_DATA_DEL



//-- by iknow... 2006.9.21 --// 호치수 업데이트 삭제..
	//if(m_ArcDimReactor) {
	//	m_ArcDimReactor->delFromAll();
	//	delete m_ArcDimReactor;
	//}
}
