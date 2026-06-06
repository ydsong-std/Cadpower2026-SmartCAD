// CpDbFile.h: interface for the CpDbFile class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPDBFILE_H__D877FFF8_2FB3_4DF8_8861_432EEB11B2D7__INCLUDED_)
#define AFX_CPDBFILE_H__D877FFF8_2FB3_4DF8_8861_432EEB11B2D7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CpDbFile  
{
public:
	bool EraseVirtualEnt(CpObjPtrList *pPtrList);
	bool CreateVirtualEnt(const AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList, bool isModel = true);
	bool ExtractEnts(const AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList, CpObjPtrList *pBufList);
	bool FindFirstEnts(const CpObjPtrList *pBufList, CpDbObject *&pFirstObj);
	bool CreateFromList(CpObjPtrList *pPtrList, CpObjPtrList *pBufList, CpDbObject *pFirstObj, bool isModel = true);

	bool LogProc_Final();
	bool IsValidDim(const AcDbEntity *pEntity, bool isModel = true);
	int SelectByLayer(const AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList, bool isModel = true);
	bool Select4Dim(bool isModel = true);
	bool Select4Text(bool isModel = true);
	int SelectFiltering(const AcDbEntity *pSrcEnt, const AcDbEntity *pTarEnt);
	int SelTextFiltering(const AcDbEntity *pSrcEnt, const AcDbEntity *pTarEnt);
	int SelectByCross(const AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList, bool isModel = true);
//	int SelectByWindow(const AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList, bool isModel = true);
//	int SelectIfText(const AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList, bool isModel = true);
	int LogProcess();
	bool LogProc_SrcMS();
	bool LogProc_SrcPS();
	bool LogProc_TarMS();
	bool LogProc_TarPS();
	CpObjList *GetModelEntList() { return m_pMEntList; }
	CpObjList *GetPaperEntList() { return m_pPEntList; }
	int Compare();
	int CompareEachSpace(CpDbCompare *pComp, bool isModel = true);
	bool CloseFile();
	bool OpenFile();
	CpDbFile();
	CpDbFile(const TCHAR *filename, CpDbFile *pSourceFile = NULL);	
	virtual ~CpDbFile();

private:
	AcDbObjectIdArray m_arVirtualId; // virtual object Ids...

	bool m_bIsLayerFrozen; // 아... 막 화난다...

	AcApDocument *m_pDocument; // 해당 파일의 document 포인터.
//	AcDbDatabase *m_pDatabase; // 필요할지 모르니 일단 막아둔다.
	CpObjList *m_pMEntList; // model space의 Entity list.
	CpObjList *m_pPEntList; // paper space의 Entity list.
	CpDbFile *m_pSourceFile; // Source file의 객체에 대한 포인터.
	CString m_strFileName; // 해당 파일 이름.
};

#endif // !defined(AFX_CPDBFILE_H__D877FFF8_2FB3_4DF8_8861_432EEB11B2D7__INCLUDED_)
