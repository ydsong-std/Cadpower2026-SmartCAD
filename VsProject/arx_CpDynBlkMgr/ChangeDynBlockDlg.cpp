// ChangeDynBlockDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ChangeDynBlockDlg.h"



extern BOOL ExtractBlockIcon(const AcDbBlockTableRecord* pBTR,CImageList& imageList);

// CChangeDynBlockDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CChangeDynBlockDlg, CDialog)
CChangeDynBlockDlg::CChangeDynBlockDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CChangeDynBlockDlg::IDD, pParent)
{
	m_pRoot = NULL;
	m_strBlockName = _T("");
}

CChangeDynBlockDlg::~CChangeDynBlockDlg()
{
	ClearPropItemInfo();
}

void CChangeDynBlockDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BLOCK_LIST, m_blockList);
}


BEGIN_MESSAGE_MAP(CChangeDynBlockDlg, CDialog)
	ON_NOTIFY(LVN_ITEMCHANGING, IDC_BLOCK_LIST, OnLvnItemchangingBlockList)
END_MESSAGE_MAP()


// CChangeDynBlockDlg 메시지 처리기입니다.

BOOL CChangeDynBlockDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	InitBlockList();
	CreatePropTree();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CChangeDynBlockDlg::InitBlockList()
{
	CStringArray blockNameList;

	m_blockList.InsertColumn(0,_T(""),LVCFMT_LEFT,250,0);

	m_ImageList.Create(32, 32, ILC_COLOR32 | ILC_MASK, 0, 1);
	m_blockList.SetImageList(&m_ImageList,LVSIL_SMALL);
	
//	int nWidth = -1;

	for(int i=0;i<m_bidArr.length();i++)
	{
		AcDbObjectId bid = m_bidArr[i];
		
		AcDbBlockTableRecord* pBlockRecord=NULL;
		if(acdbOpenObject(pBlockRecord,bid,AcDb::kForRead)!=Acad::eOk) continue;
		
		if(pBlockRecord==NULL) continue;

		TCHAR* szBlockName;
		pBlockRecord->getName(szBlockName);
		
		CString strBlockName;
		strBlockName = szBlockName;	// x64...

		if(szBlockName!=NULL) free(szBlockName);		
		
		if(!ExtractBlockIcon(pBlockRecord,m_ImageList))
		{
			HICON		hIconIn			= NULL;	
			HINSTANCE	hInstResource	= NULL;

			// Find correct resource handle
			hInstResource = AfxFindResourceHandle(MAKEINTRESOURCE(IDI_EMPTY_BLOCK), RT_GROUP_ICON);

			// Set icon when the mouse is IN the button
			hIconIn = (HICON)::LoadImage(hInstResource, MAKEINTRESOURCE(IDI_EMPTY_BLOCK), IMAGE_ICON, 32, 32, 0);

			//HICON hIcon = LoadIcon(IDI_EMPTY);
			int ret = m_ImageList.Add(hIconIn);
			::DeleteObject(hIconIn);
		}

		m_blockList.InsertItem(i,strBlockName,i);
		
		//int tw = (int)(3.0*m_blockList.GetStringWidth(strBlockName)/2);
	//	if(tw > nWidth) nWidth = tw;

		pBlockRecord->close();
	}

	//m_blockList.SetColumnWidth(0,nWidth);
}


void CChangeDynBlockDlg::CreatePropTree()
{
	DWORD dwStyle;
	CRect rc;

	// PTS_NOTIFY - CPropTree will send notification messages to the parent window
	dwStyle = WS_CHILD|WS_VISIBLE|PTS_NOTIFY;

	rc.SetRect(230,30,490,366);

	// Create CPropTree control
	m_propTree.Create(dwStyle, rc, this, IDC_PROPERTYTREE);
	m_propTree.SetFont(GetFont());

	CPropTreeItem* pRoot;

	pRoot = m_propTree.InsertItem(new CPropTreeItem());
	pRoot->SetLabelText(_T("매개변수 리스트"));
	
	m_pRoot = pRoot;
	
	pRoot->Expand(); // have this item expanded by default

}


void CChangeDynBlockDlg::OnLvnItemchangingBlockList(NMHDR *pNMHDR, LRESULT *pResult)
{
//-- by iknow... 2006.6.28 --//	아이템 전환시 시간차로 오류발생
	DeletePropList();
	ClearPropItemInfo();
	m_propTree.ClearVisibleList();
//

	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	
	int nIndex = pNMLV->iItem;

	CString strBlockName;
	strBlockName = m_blockList.GetItemText(nIndex,0);

	ShowProperty(strBlockName);

	*pResult = 0;
}


void CChangeDynBlockDlg::ShowProperty(CString strBlockName)
{
	AcDbObjectId blockId;
	
//-- by iknow... 2006.6.28 --//	아이템 전환시 시간차로 오류발생 OnLvnItemchangingBlockList 로 이동...
	//DeletePropList();
	//ClearPropItemInfo();
//

	if(m_pRoot==NULL) return;

	if(!FindBlockId(strBlockName,blockId)) return;
	
	m_strBlockName = strBlockName;
	m_curBlockId = blockId;

	BOOL bFirst = TRUE;
	for(int i=0;i<m_eidArr.length();i++){
		AcDbEntity* pEnt = NULL;

		acdbOpenObject(pEnt,m_eidArr[i],AcDb::kForRead);
		if(pEnt==NULL) continue;

		AcDbDynBlockReference dynBlock((AcDbBlockReference*)pEnt);
	
		if(blockId == dynBlock.dynamicBlockTableRecord())
		{
			AcDbDynBlockReferencePropertyArray propArr;
			dynBlock.getBlockProperties(propArr);
			
			for(int j=0;j<propArr.length();j++){
				AcDbDynBlockReferenceProperty prop= propArr[j];
#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
				AcDb::DwgDataType propType;
#else
				AcDbEvalVariant::Type propType;
#endif
				propType = prop.propertyType();
				
				CString strVal;
				strVal = VariantToString(prop.value(),propType,prop.unitsType());
				
				if(prop.readOnly() || prop.show()==false) continue;
#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
				if(propType == AcDb::kDwgInt16 ||
				   propType == AcDb::kDwgText ||
				   propType == AcDb::kDwgReal ||
				   propType == AcDb::kDwgInt32)
#else
				if(propType == AcDbEvalVariant::kShort ||
				   propType == AcDbEvalVariant::kString ||
				   propType == AcDbEvalVariant::kDouble ||
				   propType == AcDbEvalVariant::kLong)
#endif
				{
					CString propName,propDesc;
					
					propName = (const TCHAR*)prop.propertyName();	// x64...
					propDesc = (const TCHAR*)prop.description();
					
					
					if(bFirst)
					{			
						CStringArray values;					
						GetPropValues(prop,values);
						
						PROPITEM* pPropItem = new PROPITEM;

						if(values.GetSize()>0)
						{						
							CPropTreeItemCombo* pCombo;
							pCombo = (CPropTreeItemCombo*)m_propTree.InsertItem(new CPropTreeItemCombo(), m_pRoot);
							pCombo->SetLabelText(propName);
							pCombo->SetInfoText(propDesc);
							pCombo->CreateComboBox(WS_CHILD|WS_VSCROLL|CBS_DROPDOWNLIST);								
							
							pPropItem->strPropName = propName;
							pPropItem->pItemCtrl = (LPVOID)pCombo;
							pPropItem->nPropCount = 1;
							pPropItem->strVal = strVal;
							pPropItem->nType =0;

							for(int k=0;k<values.GetSize();k++)
							{
								int idx = pCombo->AddString(values.GetAt(k));

								pPropItem->valList.Add(values.GetAt(k));
								pCombo->SetItemData(idx,(DWORD_PTR)idx);	//-- by iknow... 2007.5.2 --// x64 Migration								
							}
						}
						else
						{				
							CPropTreeItemEdit* pEdit;
							
							pEdit = (CPropTreeItemEdit*)m_propTree.InsertItem(new CPropTreeItemEdit(), m_pRoot);
							pEdit->SetLabelText(propName);
							pEdit->SetInfoText(propDesc);
							//pEdit->SetItemValue((LPARAM)_T("This text is editable"));

							pPropItem->strPropName = propName;
							pPropItem->strVal = strVal;
							pPropItem->pItemCtrl = (LPVOID)pEdit;
							pPropItem->nPropCount = 1;
							pPropItem->nType =1;
						}
						m_propMap[propName] = pPropItem;
					}
					else
					{
						PROPITEM* pItem = m_propMap[propName];
						if(pItem!=NULL){
							if(pItem->strVal.CompareNoCase(strVal)!=0) pItem->nPropCount++;
						}
					}
				
				}				
			}
			m_pRoot->Expand();		
			bFirst = FALSE;
		}
		pEnt->close();
	}	

	CPropItemMapIter it;

	CString strTemp = _T("*다양함*");

	for(it = m_propMap.begin(); it != m_propMap.end(); it++) {
		PROPITEM* pItem = (PROPITEM*)(*it).second;		
		if(pItem==NULL) continue;
		
		if(pItem->nType==0){
			CPropTreeItemCombo* pCombo = (CPropTreeItemCombo*)pItem->pItemCtrl;

			if(pItem->nPropCount==1){
				int pos = pCombo->FindString(0,(LPCTSTR)pItem->strVal);
				if(pos>=0 && pos<pItem->valList.GetSize()){			
					pCombo->SetCurSel(pos);
					pCombo->SetItemValue((LPARAM)pos);
				}
			}
			else{				
				int idx = pCombo->AddString(strTemp);		
				pItem->valList.Add(strTemp);
				//pCombo->SetItemData(idx,idx);
				pCombo->SetItemData(idx,(DWORD_PTR)idx);	//-- by iknow... 2007.5.2 --// x64 Migration

				pCombo->SetCurSel(idx);
				pCombo->SetItemValue((LPARAM)idx);
			}
		}
		else{
			CPropTreeItemEdit* pEdit = (CPropTreeItemEdit*)pItem->pItemCtrl;

			if(pItem->nPropCount==1) pEdit->SetItemValue((LPARAM)((LPCTSTR)pItem->strVal));			
			else pEdit->SetItemValue((LPARAM)_T("*다양함*"));						
		}
	}
}

void CChangeDynBlockDlg::GetPropList(CStringArray& nameList,CStringArray& valList)
{
	CPropItemMapIter it;

	for(it = m_propMap.begin(); it != m_propMap.end(); it++) {
		PROPITEM* pItem = (PROPITEM*)(*it).second;		
		if(pItem==NULL) continue;
		
		CString strVal;

		if(pItem->nType==0){
			CPropTreeItemCombo* pCombo = (CPropTreeItemCombo*)pItem->pItemCtrl;
			
			int pos =(int)pCombo->GetItemValue();			

			if(pos>=0 && pos<pItem->valList.GetSize()){			
				strVal = pItem->valList.GetAt(pos);				
				nameList.Add(pItem->strPropName);
				valList.Add(strVal);			
			}			
			
		}
		else{
			CPropTreeItemEdit* pEdit = (CPropTreeItemEdit*)pItem->pItemCtrl;

			strVal = (LPCTSTR)pEdit->GetItemValue();	// x64...

			nameList.Add(pItem->strPropName);
			valList.Add(strVal);			
		}		
	}
}

void CChangeDynBlockDlg::ClearPropItemInfo()
{
	CPropItemMapIter it;

	for(it = m_propMap.begin(); it != m_propMap.end(); it++) {
		delete (*it).second;		
	}
	m_propMap.clear();
}




BOOL CChangeDynBlockDlg::FindBlockId(CString strBlockName,AcDbObjectId& blockId)
{
	for(int i=0;i<m_bidArr.length();i++)
	{
		AcDbObjectId bid = m_bidArr[i];

		AcDbBlockTableRecord* pBlockRecord=NULL;
		if(acdbOpenObject(pBlockRecord,bid,AcDb::kForRead)!=Acad::eOk) continue;

		if(pBlockRecord==NULL) continue;

		TCHAR* szBlockName;
		pBlockRecord->getName(szBlockName);

		CString strName;
		strName = szBlockName;	// x64...

		if(szBlockName!=NULL) free(szBlockName);		

		if(strName.CompareNoCase(strBlockName)==0){
			pBlockRecord->close();
			blockId = bid;
			return TRUE;
		}
		pBlockRecord->close();
	}
	return FALSE;
}

void CChangeDynBlockDlg::DeletePropList()
{	
	if(m_pRoot==NULL) return;

	m_propTree.DeleteAllItems();

	CPropTreeItem* pRoot;

	pRoot = m_propTree.InsertItem(new CPropTreeItem());
	pRoot->SetLabelText(_T("매개변수 리스트"));

	m_pRoot = pRoot;

}

void CChangeDynBlockDlg::GetPropValues(AcDbDynBlockReferenceProperty prop,CStringArray& values)
{
	AcDbEvalVariantArray val;
	prop.getAllowedValues(val);

#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
	AcDb::DwgDataType propType;
#else
	AcDbEvalVariant::Type propType;
#endif
	propType = prop.propertyType();

	for(int i=0;i<val.length();i++)
	{
		CString strVal = VariantToString(val[i],propType,prop.unitsType());
		
		values.Add(strVal);
	}
}

#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))

CString CChangeDynBlockDlg::VariantToString(AcDbEvalVariant val,AcDb::DwgDataType type,AcDbDynBlockReferenceProperty::UnitsType unit)
{
	CString strTemp;

	switch(val.restype)
	{
	case AcDb::kDwgInt16:	strTemp.Format(_T("%d"), val.resval.rint);   break;
	case AcDb::kDwgInt32:	strTemp.Format(_T("%ld"),val.resval.rlong);  break;
	case AcDb::kDwgReal:
		if(unit == AcDbDynBlockReferenceProperty::kAngular){		
			strTemp.Format(_T("%g"), XRTD(val.resval.rreal));  
		}
		else{
			strTemp.Format(_T("%g"), val.resval.rreal);  
		}
		break;
	case AcDb::kDwgText:	strTemp =  val.resval.rstring;	break;	// x64...
	}
	
	return strTemp;
}

#else

CString CChangeDynBlockDlg::VariantToString(AcDbEvalVariant val,AcDbEvalVariant::Type type,AcDbDynBlockReferenceProperty::UnitsType unit)
{
	CString strTemp;

	switch(val.restype)
	{
	case AcDbEvalVariant::kShort:	strTemp.Format(_T("%d"), val.resval.rint);   break;
	case AcDbEvalVariant::kLong:	strTemp.Format(_T("%ld"),val.resval.rlong);  break;
	case AcDbEvalVariant::kDouble:
		if(unit == AcDbDynBlockReferenceProperty::kAngular){		
			strTemp.Format(_T("%g"), XRTD(val.resval.rreal));  
		}
		else{
			strTemp.Format(_T("%g"), val.resval.rreal);  
		}
		break;
	case AcDbEvalVariant::kString:	strTemp =  val.resval.rstring;	break;	// x64...
	}
	
	return strTemp;
}

#endif
