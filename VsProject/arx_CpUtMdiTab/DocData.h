// docdata.h : include file for document specific data
//      an instance of this class is automatically created
//      and managed by the AsdkDataManager class
//      see the AsdkDmgr.h DocData.cpp for more datail
#if !defined(AFX_DOCDATA_H__C1E60A05_9B29_472B_B95F_AEA44052D906__INCLUDED_)
#define AFX_DOCDATA_H__C1E60A05_9B29_472B_B95F_AEA44052D906__INCLUDED_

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
	CDocData(const CDocData &data) ;
	~CDocData();

	CDocData(int n);

	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_DATA(CDocData)
//	CpAoDocReactorDatabase* m_pCpAoDocReactorDatabase;
//	CpAoTransactionReactor* m_pCpAoTransactionReactor;
//	CpAoEdInputContextReactor* m_pCpAoEdInputContextReactor;
	//}}AFX_ARX_DATA

	// TODO: here you can add your variables
	//       which depends on a document / database.
	int m_nIndex;
};

#endif
