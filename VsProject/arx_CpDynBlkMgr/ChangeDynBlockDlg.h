#ifndef _CHANGEDYNBLOCK_DLG_H
#define _CHANGEDYNBLOCK_DLG_H

#include "resource.h"
#include "dbdynblk.h"	// 16.2 추가 기능..


#pragma warning (disable : 4786)

#include <map>

typedef struct
{	
	CString		strPropName;	
	CString		strVal;
	int			nType;
	LPVOID		pItemCtrl;
	int			nPropCount;
	CStringArray valList;
}PROPITEM;

typedef std::map<CString,PROPITEM*> CPropItemMap;
typedef CPropItemMap::iterator		CPropItemMapIter;


// CChangeDynBlockDlg 대화 상자입니다.

class CChangeDynBlockDlg : public CDialog
{
	DECLARE_DYNAMIC(CChangeDynBlockDlg)

public:
	CChangeDynBlockDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CChangeDynBlockDlg();

	void	SetObjectList(AcDbObjectIdArray& idArr){ m_eidArr = idArr;};	
	void	GetObjectList(AcDbObjectIdArray& idArr){ idArr = m_eidArr;};
	void	SetBlockList(AcDbObjectIdArray& idArr){ m_bidArr = idArr;};	
	void	GetBlockList(AcDbObjectIdArray& idArr){ idArr = m_bidArr;};
	CString GetBlockName(){ return m_strBlockName;};
	AcDbObjectId GetBlockId(){ return m_curBlockId;};
	void	GetPropList(CStringArray& nameList,CStringArray& valList);


// 대화 상자 데이터입니다.
	enum { IDD = IDD_CHDBLOCK_DLG };

protected:
	CPropTree		m_propTree;
	CListCtrl		m_blockList;
	CImageList		m_ImageList;
	CPropTreeItem*	m_pRoot;
	CString			m_strBlockName;
	AcDbObjectId	m_curBlockId;

	CPropItemMap	m_propMap;

	AcDbObjectIdArray m_bidArr;
	AcDbObjectIdArray m_eidArr;
	
	void	CreatePropTree();	
	void	InitBlockList();
	void	ShowProperty(CString strBlockName);
	BOOL	FindBlockId(CString strBlockName,AcDbObjectId& blockId);
	void	DeletePropList();
	void	GetPropValues(AcDbDynBlockReferenceProperty prop,CStringArray& values);
	void	ClearPropItemInfo();

#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
	CString VariantToString(AcDbEvalVariant val,AcDb::DwgDataType type,AcDbDynBlockReferenceProperty::UnitsType unit);
#else
	CString VariantToString(AcDbEvalVariant val,AcDbEvalVariant::Type type,AcDbDynBlockReferenceProperty::UnitsType unit);
#endif
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnLvnItemchangingBlockList(NMHDR *pNMHDR, LRESULT *pResult);
};


#endif