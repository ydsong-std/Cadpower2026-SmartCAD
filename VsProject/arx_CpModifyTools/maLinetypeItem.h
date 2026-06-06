// maLinetypeItem.h: interface for the maLinetypeItem class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MALINETYPEITEM_H__F344F5C2_1854_11D5_ADBA_00A024288064__INCLUDED_)
#define AFX_MALINETYPEITEM_H__F344F5C2_1854_11D5_ADBA_00A024288064__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class maLinetypeItem : public CObject  
{
public:
	AcDbObjectId	m_linetypeId;
	CString m_stName;

	maLinetypeItem();
	virtual ~maLinetypeItem();

};

#endif // !defined(AFX_MALINETYPEITEM_H__F344F5C2_1854_11D5_ADBA_00A024288064__INCLUDED_)
