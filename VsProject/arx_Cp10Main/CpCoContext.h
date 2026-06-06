// CpCoContext.h: interface for the CpCoContext class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPCOCONTEXT_H__2F9542E2_492E_40E7_8848_9C2D34047658__INCLUDED_)
#define AFX_CPCOCONTEXT_H__2F9542E2_492E_40E7_8848_9C2D34047658__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CpCoContext : public AcEdUIContext  
{
public:
	CpCoContext(CString strResFile, CString strResName, const AcRxClass *pClass = NULL);
	~CpCoContext();
    CString getClassName() { return m_strClass; }
    virtual void* getMenuContext(const AcRxClass *pClass, const AcDbObjectIdArray& ids) ;
    virtual void  onCommand(Adesk::UInt32 cmdIndex);
    virtual void  OnUpdateMenu();

private:
	CString m_strResFile;	//리소스의 파일명..
	CString m_strClass;		//등록될 클래스.
    CMenu*	m_pMenu;
    HMENU	m_tempHMenu;

};

#endif // !defined(AFX_CPCOCONTEXT_H__2F9542E2_492E_40E7_8848_9C2D34047658__INCLUDED_)
