// Dlg_CSN.cpp : implementation file
//

#include "stdafx.h"
#include "Dlg_CSN.h"

#include "maEraseObjItem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dlg_CSN dialog


Dlg_CSN::Dlg_CSN(CWnd* pParent /*=NULL*/)
	: CDialog(Dlg_CSN::IDD, pParent)
{
	//{{AFX_DATA_INIT(Dlg_CSN)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT	
}


void Dlg_CSN::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Dlg_CSN)
	DDX_Control(pDX, IDC_CSN_LIST, m_ctrlEraseList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Dlg_CSN, CDialog)
	//{{AFX_MSG_MAP(Dlg_CSN)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Dlg_CSN message handlers

BOOL Dlg_CSN::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	InitMatListHeader();
	InitMatList();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void Dlg_CSN::InitMatListHeader()
{
	// Setting ListCtrl Header
	//
	int i;
	int nColNum = 3;
	int colWid[] = {40,50,100};
	//int iItem = 0, iSubItem, iActualItem;
	LV_COLUMN	lvcolumn;
	//LV_ITEM lvitem;
	TCHAR rgtsz[3][12] = {
			_T("번호"),
			_T("Color"),
			_T("Entity 갯수")
	};


	for(i=0; i<nColNum; i++){
		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH | LVCF_ORDER;
		lvcolumn.fmt = LVCFMT_LEFT;
		lvcolumn.pszText = rgtsz[i];
		lvcolumn.iSubItem = i;
		lvcolumn.iOrder = i;
		lvcolumn.cx = colWid[i];//rect.Width() / 4;  
		m_ctrlEraseList.InsertColumn(i, &lvcolumn);  
	}
}

void Dlg_CSN::InitMatList()
{
	// Setting ListCtrl Header
	//
	int iItem = 0, iSubItem, iActualItem;
	LV_ITEM lvitem;

	// Setting ListCtrl Body
	AcDbObjectId	objId;
	CString msg;

//	Modify by iknow.......  for MDI
//	CObList	*pList = &g_eraseItemList;
//	POSITION pos1, pos = pList->GetHeadPosition();
	POSITION pos1, pos = m_pList.GetHeadPosition();
	maEraseObjItem	*pItem = NULL;

	int nIdx = 0;

	while(pos)
	{
		pos1 = pos;
		pItem = (maEraseObjItem *) m_pList.GetNext(pos);
		ASSERT(pItem);
		iActualItem = 0;

		for (int j=0; j<3; j++)
		{
			iSubItem = j; //-- by iknow... 2003.05.22 --//
			lvitem.mask = LVIF_TEXT | (iSubItem == 0? LVIF_IMAGE : 0);
			lvitem.iItem = (iSubItem == 0)? iItem : iActualItem;
			lvitem.iSubItem = iSubItem;
			lvitem.iImage = (iItem%2)?0:2;

			if(j == 0)
			{
				msg.Format(_T("%d"), nIdx++);
			}
			if(j == 1)
			{
				msg.Format(_T("%d"), pItem->m_nColor);	
			}
			if(j == 2)
			{
				msg.Format(_T("%d"), pItem->m_eraseObjIdArr.length());	
			}

			// Data Setting LV_ITEM;
			lvitem.pszText = msg.GetBuffer(msg.GetLength());

			// Insert Data from ListCtrl
			if (j == 0)
				iActualItem = m_ctrlEraseList.InsertItem(&lvitem);
			else
				m_ctrlEraseList.SetItem(&lvitem);
		}
	}
}

POSITION Dlg_CSN::GetSelectPos()
{
	return m_selectPos;
}

void Dlg_CSN::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(true);

	int nItem = m_ctrlEraseList.GetNextItem(-1, LVNI_SELECTED);
	if (nItem == -1)	return;

	do {
		int nCol = _ttoi(m_ctrlEraseList.GetItemText(nItem, 1)); // 1 Color	
		AcDbObjectIdArray objIdArr;
		if (!m_pList.getObjectIdArr(nCol, objIdArr))
			return;
//-- by iknow... 2004.04.26 --//
//	레이어가 잠겨 있으면 해당 레이어 skip...
		AcDbEntity* pEnt;
		Acad::ErrorStatus es;
		for (int i=0;i<objIdArr.length();i++) {
			es = acdbOpenObject(pEnt, objIdArr.at(i), AcDb::kForWrite);
			if (es==Acad::eOk) {
				pEnt->setVisibility(AcDb::kVisible);
				pEnt->close();
			}
			else if(es==Acad::eOnLockedLayer)
				continue;
		}
	}
	while((nItem = m_ctrlEraseList.GetNextItem(nItem, LVNI_SELECTED)) > -1);


/*
		int nItem = m_ctrlEraseList.GetNextSelectedItem(itempos);
		int nCol = atoi(m_ctrlEraseList.GetItemText(nItem, 1)); // 1 Color

//blocked by iknow.......  for MDI
//		CObList	*pList = &g_eraseItemList;
//		POSITION pos1, pos = pList->GetHeadPosition();
		POSITION pos1, pos = m_pList.GetHeadPosition();
		maEraseObjItem	*pItem = NULL;


		while(pos)
		{
			pos1 = pos;
			pItem = (maEraseObjItem *) m_pList.GetNext(pos);
//			pItem = (maEraseObjItem *) pList->GetNext(pos);
			if(pItem->m_nColor == nCol)
			{
				m_selectPos = pos1;
			}
		}
	}
	else
	{
		m_selectPos = NULL;
	}
*/


	CDialog::OnOK();
}
