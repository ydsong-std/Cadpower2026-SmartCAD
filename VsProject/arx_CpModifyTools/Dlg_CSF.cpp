// Dlg_CSF.cpp : implementation file
//

#include "stdafx.h"
#include "Dlg_CSF.h"

#include "maEraseObjItem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dlg_CSF dialog


Dlg_CSF::Dlg_CSF(CWnd* pParent /*=NULL*/)
	: CDialog(Dlg_CSF::IDD, pParent)
{
//	m_nSelectColor = -1;
//	m_nColNum	= 0;
	//{{AFX_DATA_INIT(Dlg_CSF)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void Dlg_CSF::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Dlg_CSF)
	DDX_Control(pDX, IDC_CSF_LIST, m_ctrlEraseList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Dlg_CSF, CDialog)
	//{{AFX_MSG_MAP(Dlg_CSF)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Dlg_CSF message handlers

int Dlg_CSF::GetSelectColor()
{
	return m_nSelectColor;
}

void Dlg_CSF::InitMatListHeader()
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

void Dlg_CSF::InitMatList()
{
	int iItem = 0, iSubItem, iActualItem;
	LV_ITEM lvitem;

	AcDbObjectId	objId;
	CString msg;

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

/*
	// Setting ListCtrl Header
	//
	int iItem = 0, iSubItem, iActualItem;
	LV_ITEM lvitem;

	// Setting ListCtrl Body
	AcDbObjectId	objId;
	CString msg;

	int nIdx = 0;

	//while(pos)
	for(int i=0; i<m_nColNum; i++)
	{
		for (int j=0; j<2; j++)
		{
			lvitem.mask = LVIF_TEXT | (iSubItem == 0? LVIF_IMAGE : 0);
			lvitem.iItem = (iSubItem == 0)? iItem : iActualItem;
			lvitem.iSubItem = j;
			lvitem.iImage = (iItem%2)?0:2;

			if(j == 0)
			{
				msg.Format("%d", nIdx++);
			}
			if(j == 1)
			{
				msg.Format("%d", m_pColor[i]);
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
*/
}

BOOL Dlg_CSF::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	InitMatListHeader();
	InitMatList();	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void Dlg_CSF::OnOK() 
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
				pEnt->setVisibility(AcDb::kInvisible);
				pEnt->close();
			}
			else if(es==Acad::eOnLockedLayer)
				continue;
		}
	}
	while((nItem = m_ctrlEraseList.GetNextItem(nItem, LVNI_SELECTED)) > -1);

/*
	UpdateData(true);

	POSITION itempos = NULL;
	itempos = m_ctrlEraseList.GetFirstSelectedItemPosition();
	if(itempos != NULL)
	{
		int nItem = m_ctrlEraseList.GetNextSelectedItem(itempos);
		int nCol = atoi(m_ctrlEraseList.GetItemText(nItem, 1));

		for(int i=0; i<m_nColNum; i++)
			if(m_pColor[i] == nCol)
			{
				m_nSelectColor = nCol;
			}
	}
	else
	{
		m_nSelectColor = -1;
	}
*/
	CDialog::OnOK();
}

void Dlg_CSF::SetColorPtr(int *pColor)
{
	m_pColor = pColor;
}

void Dlg_CSF::SetColorNum(int nNum)
{
	m_nColNum = nNum;
}
