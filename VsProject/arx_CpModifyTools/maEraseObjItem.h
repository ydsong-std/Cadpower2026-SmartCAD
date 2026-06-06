// maEraseObjItem.h: interface for the maEraseObjItem class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAERASEOBJITEM_H__0983006C_7F82_4E63_BBCA_42E475511B05__INCLUDED_)
#define AFX_MAERASEOBJITEM_H__0983006C_7F82_4E63_BBCA_42E475511B05__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class maEraseObjItem : public CObject  
{
public:
	int	m_nColor;
	AcDbObjectIdArray m_eraseObjIdArr;

	maEraseObjItem();
	virtual ~maEraseObjItem();

};

#endif // !defined(AFX_MAERASEOBJITEM_H__0983006C_7F82_4E63_BBCA_42E475511B05__INCLUDED_)
