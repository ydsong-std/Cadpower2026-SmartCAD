// docdata.h : include file for document specific data
//      an instance of this class is automatically created
//      and managed by the AsdkDataManager class
//      see the AsdkDmgr.h DocData.cpp for more datail



//#include "ArcDimensionReactor.h"





#if !defined(AFX_DOCDATA_H__B3E5DDF5_A92B_44EE_BFA3_91BA340919B7__INCLUDED_)
#define AFX_DOCDATA_H__B3E5DDF5_A92B_44EE_BFA3_91BA340919B7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

////////////////////////////////////////////////////
//
// Here you can store the document / database
// related data.
//
class CDocData
{
public:
	CDocData();
	~CDocData();

	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_DATA(CDocData)
	//}}AFX_ARX_DATA

	// TODO: here you can add your variables
	//       which depends on a document / database.

//-- by iknow... 2006.9.21 --// 호치수 업데이트 삭제..
	//ArcDimensionReactor* m_ArcDimReactor;
};

#endif
