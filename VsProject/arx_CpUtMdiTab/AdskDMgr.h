// (C) Copyright 1990-1999 by Autodesk, Inc. 
//
// Permission to use, copy, modify, and distribute this software in
// object code form for any purpose and without fee is hereby granted, 
// provided that the above copyright notice appears in all copies and 
// that both that copyright notice and the limited warranty and
// restricted rights notice below appear in all supporting 
// documentation.
//
// AUTODESK PROVIDES THIS PROGRAM "AS IS" AND WITH ALL FAULTS. 
// AUTODESK SPECIFICALLY DISCLAIMS ANY IMPLIED WARRANTY OF
// MERCHANTABILITY OR FITNESS FOR A PARTICULAR USE.  AUTODESK, INC. 
// DOES NOT WARRANT THAT THE OPERATION OF THE PROGRAM WILL BE
// UNINTERRUPTED OR ERROR FREE.
//
// Use, duplication, or disclosure by the U.S. Government is subject to 
// restrictions set forth in FAR 52.227-19 (Commercial Computer
// Software - Restricted Rights) and DFAR 252.227-7013(c)(1)(ii)
// (Rights in Technical Data and Computer Software), as applicable.

#ifndef _ADSKDMGR_H_
#define _ADSKDMGR_H_ 1

#include "acdocman.h"

//----- Defines
//-----     #pragma warning(disable: 4786)
//----- in your precompiled header to get rid of this warning

//----- 'DEBUG workaround' prevents the #include <map> statement in AdskDMgr.h
//----- from pulling in "use_ansi.h" that would force the debug CRT through #pragma-s.
#if defined(_DEBUG) && (defined (_AFXDLL) || !defined (_WINDLL)) && !defined(_FULLDEBUG_)
//----- The result of the above line is that arx/dbx application statically linked 
//----- to MFC will use the debug version of the c++ runtime, all other 
//----- configurations will use the release version.
#define _DMGR_DEBUG_WAS_DEFINED
#undef _DEBUG
#pragma message ("     Compiling STL header files in release mode.")
#endif
#include <map>
#ifdef _DMGR_DEBUG_WAS_DEFINED
#define _DEBUG
#undef _DMGR_DEBUG_WAS_DEFINED
#endif

#include "CpAoMdiTab.h"
extern CpAoMdiTab* gpDlgBar; // added by lado

template <class T> class AsdkDataManager : public AcApDocManagerReactor
{
public:
    AsdkDataManager()
    {
		acDocManager->addReactor(this);
    }
    ~AsdkDataManager()
    {
        acDocManager->removeReactor(this);
    }
    virtual void documentToBeDestroyed( AcApDocument *pDoc )
    {
        m_dataMap.erase(pDoc);

		// ryu code -> 이거 왜 했을까 (활성화되면 문제가 발생함)
		//if (acDocManager->documentCount() > 1 && m_bCmdActive)
		//	m_timerId = ::SetTimer(NULL, 0, 100, AsdkDataManager::TimerProc);
		//else
		//	m_bCmdActive = false;

    }

	// begin-lado
	virtual void documentCreated( AcApDocument* pDoc )
	{
		if (gpDlgBar) gpDlgBar->m_ctrlTab.Update();
	}
	virtual void documentDestroyed( const TCHAR* filename )  
	{
		if (gpDlgBar) gpDlgBar->m_ctrlTab.Update();
	}
//-- by iknow... 2006.9.4 --// 2007에서 isActiveCmd(setCurDocument) 함수 사용시 계속 호출되는 때문에 대체..
	virtual void documentActivated( AcApDocument* pDoc )
	{
		if (gpDlgBar) gpDlgBar->SelectTab(docData(pDoc).m_nIndex);
	}
	//virtual void documentBecameCurrent( AcApDocument* pDoc )
	//{
	//	if (gpDlgBar) gpDlgBar->SelectTab(docData(pDoc).m_nIndex);
	//}
//
	// end-lado

    T& docData(AcApDocument* pDoc)
    {
        std::map<AcApDocument*, T>::iterator i;
        i = m_dataMap.find(pDoc);
        if (i==m_dataMap.end())
            return  m_dataMap[ pDoc ];
        else
            return (*i).second;
    }
    T& docData()
    {
        return docData(acDocManager->curDocument());
    }

	// ryu code -> 이거 왜 했을까 (활성화되면 문제가 발생함)
	//static void CALLBACK EXPORT TimerProc(
	//	HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime)  // 2007.1 x64 Migration UINT -> UINT_PTR
	//{
	//	::KillTimer(NULL, m_timerId);	
	//	Acad::ErrorStatus es = acDocManager->closeDocument(curDoc());
	//	ASSERT(es == Acad::eOk);
	//}

	bool m_bCmdActive;

private:
    std::map<AcApDocument*, T> m_dataMap;

	static UINT_PTR m_timerId;	// 2007.1 x64 Migration	UINT -> UINT_PTR
} ;

template <class T>
UINT_PTR AsdkDataManager<T>::m_timerId = 0;	// 2007.1 x64 Migration	UINT -> UINT_PTR

#endif  //----- _ADSKDMGR_H_
