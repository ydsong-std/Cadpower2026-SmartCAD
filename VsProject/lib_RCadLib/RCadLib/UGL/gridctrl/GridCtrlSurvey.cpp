// GridCtrlEx.cpp: implementation of the CGridCtrlSurvey class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "GridCtrlSurvey.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#define IDM_COPY	1001
#define IDM_CUT		1002
#define IDM_PASTE	1003
#define IDM_INS_ROW 1004
#define IDM_DEL_ROW 1005
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CGridCtrlSurvey::CGridCtrlSurvey()
{
	this->SetListMode(TRUE);
	m_bIncreaseMode =FALSE;
}

CGridCtrlSurvey::~CGridCtrlSurvey()
{

}
void CGridCtrlSurvey::SetField(LPCTSTR str)
{
	TCHAR dump[255],item[255],buf[255];
	CString field;
	_stprintf (dump,_T("%s"),str);
	field=str;
	int length = field.GetLength();
	int i=0,pos=0,item_count=0,start=0,end=0,width=0,j=0;
	CMap<int,int,CString ,LPCTSTR> Pt;
	BOOL find=FALSE;
	CMap<int,int,int,int> FieldWidth;
	// 문장 끝까지 검색
	do
	{
		switch(dump[pos])
		{
		case ' ':
			end = pos;
			find =TRUE;
			break;
		default:
			if(pos==0)
			{
				_stscanf(dump,_T("%s"),buf);
				// 읽어내기 
				j=0;
				do
				{
					switch(buf[j])
					{
					case '[':
						buf[j]=' ';
						j=length;
						break;
					}
					j++;
				}while(j<length);
				
				_stscanf(buf,_T("%s %d"),item,&width);
				Pt[item_count]=item;
				FieldWidth[item_count]=width;
				m_Field[item]=item_count++;
			}
			else if(find)
			{
				// 앞에 있는 내용 지우기 
				for(i=start;i<=end;i++)	dump[i]=' ';
				// 번호 읽어내기 
				_stscanf(dump,_T("%s"),buf);
				// 읽어내기 
				j=0;
				do
				{
					switch(buf[j])
					{
					case '[':
						buf[j]=' ';
						j=length;
						break;
					}
					j++;
				}while(j<length);
				
				_stscanf(buf,_T("%s %d"),item,&width);
				Pt[item_count]=item;
				FieldWidth[item_count]=width;
				m_Field[item]=item_count++;
				find = FALSE;
			}
			break;
		};
		pos++;

	}while(pos<length);
	
	this->SetColumnCount(item_count);
	this->SetFixedColumnCount(1);
	this->SetFixedRowCount(1);

	GV_ITEM Item;
	Item.mask = GVIF_TEXT|GVIF_FORMAT;
	Item.nFormat = DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS;
	Item.col = 0;	

	for(i=0;i<item_count;i++)
	{
		Item.col = i;
		Item.row = 0;
		Item.strText = Pt[i];
		this->SetColumnWidth(i,FieldWidth[i]);
		this->SetItem(&Item);
	}
	this->SetColumnType(0,GVET_NUMERIC);					   

//	this->AutoSizeRow(0);
	this->Invalidate();
}

void CGridCtrlSurvey::SetText(int row, LPCTSTR field, LPCTSTR str,int nAlign,int row_h)
{
	int pos;
	if(m_Field.Lookup(field,pos)==FALSE) return ;

	if(row >= this->GetRowCount())
	{
		this->InsertRow(_T(""),-1);	
		this->SetRowHeight(row,row_h);
	}

	
	GV_ITEM Item;
	Item.mask = GVIF_TEXT|GVIF_FORMAT;
	Item.nFormat = nAlign|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS;
	Item.row = row;
	Item.col = m_Field[field];
	Item.strText = str;
	// 자료 넣기 
	this->SetItem(&Item);
}

void CGridCtrlSurvey::SetType(LPCTSTR field, int nType)
{
	int col;
	if(m_Field.Lookup(field,col))
	{
		this->SetColumnType(col,nType);
	}
}

BOOL CGridCtrlSurvey::GetText(int row, LPCTSTR field, CString& str)
{
	int pos;
	if(m_Field.Lookup(field,pos)==FALSE) return FALSE;

	if(row >= this->GetRowCount())
	{
		return FALSE;
	}
		
	
	GV_ITEM Item;
	// 자료 넣기 
	str = this->GetItemText(row,pos);
	if(str!="")
		return TRUE;
	else
		return FALSE;
}

BOOL CGridCtrlSurvey::PreTranslateMessage(LPMSG lpmsg)
{

    BOOL bHandleNow = FALSE;
    HMENU submenu;
	UINT uiT;
	
	//HYUNHO
	//if(this->GetSelectedRows()>0)
	if(this->GetSelectedCount() > 0)
	{
		
		switch (lpmsg->message)
		{
		case WM_RBUTTONUP:

			// Load the menu.
			submenu = CreatePopupMenu();
			// Get the pop-up menu.
			uiT = MF_STRING | MF_BYCOMMAND; 
			AppendMenu(submenu, uiT, IDM_COPY,    _T("복      사"));  
			AppendMenu(submenu, uiT, IDM_CUT,     _T("오려 내기"));
			AppendMenu(submenu, uiT, IDM_PASTE,   _T("붙  이  기"));
			AppendMenu(submenu, MF_SEPARATOR, 0, NULL); 
			AppendMenu(submenu, uiT, IDM_INS_ROW, _T("행   삽 입"));
			AppendMenu(submenu, uiT, IDM_DEL_ROW, _T("행   삭 제"));
			// Post the menu.
			TrackPopupMenuEx(submenu,TPM_LEFTALIGN|TPM_RIGHTBUTTON,
				lpmsg->pt.x,lpmsg->pt.y,
	//			point.x,    point.y,
				this->m_hWnd,NULL);

			break;
		case WM_COMMAND:
			DWORD wID = LOWORD(lpmsg->wParam); 
			switch(wID)
			{
			case IDM_COPY:
				this->OnEditCopy();
				break;
			case IDM_CUT:
				this->OnEditCut();
				break;
			case IDM_PASTE:
				this->OnEditPaste();
				break;
			case IDM_INS_ROW:
				this->InsertCurRows();
				break;
			case IDM_DEL_ROW:
				this->DeleteCurRows();
				break;
			};
			break;
		}
	}
	if (lpmsg->message==WM_KEYDOWN && (lpmsg->wParam == VK_RETURN /*|| lpmsg->wParam == VK_RIGHT*/))
	{
		lpmsg->wParam=NULL;
		CGridCtrl::PreTranslateMessage(lpmsg);
		
		CCellID cell = this->GetFocusCell();
		if(cell.col<this->GetColumnCount() 
			&& cell.row<this->GetRowCount())
		{			
			if(cell.col==this->GetColumnCount()-1 )
			{			
				if(cell.row<this->GetRowCount()-1)
				{
					cell.row++;			
					cell.col=this->GetFixedColumnCount();
					this->SetFocusCell(cell);
					return TRUE;
				}
				else if(cell.row==this->GetRowCount()-1)
				{
					if(m_bIncreaseMode==TRUE)
					{
						int nRow = this->GetRowCount();
						CString dump;dump.Format(_T("%d"),nRow);
						this->InsertRow(dump,-1);
						this->AutoSizeRow(nRow);
						this->Invalidate();
						this->SetTopRow(nRow,FALSE);
						lpmsg->wParam=VK_RIGHT;
					}
					else
						lpmsg->wParam=VK_TAB;
				}
			}
			else 
				lpmsg->wParam=VK_RIGHT;
		}
	}
	return CGridCtrl::PreTranslateMessage(lpmsg);
    //return bHandleNow;

}

void CGridCtrlSurvey::DeleteCurRows()
{
	int	   rows=this->GetRowCount();
	for(int k=rows-1;k>0;k--)
	{
		if(this->IsRowSelected(k))
		{
			this->DeleteRow(k);
		}
	}
	Invalidate();
}

void CGridCtrlSurvey::InsertCurRows()
{
   int	rows=this->GetRowCount();
   int h = this->GetRowHeight(0);
   for(int k=rows-1;k>0;k--)
   {
	   if(this->IsRowSelected(k))
	   {
		   this->InsertRow(_T(""),k+1);
		   this->SetRowHeight(k+1,h);
	   }
   }
   this->Invalidate();
}

void CGridCtrlSurvey::ClearAllRows()
{
	int rows = this->GetRowCount();
	int cols = this->GetColumnCount();
	for(int k=1;k<rows;k++)
	{
		for(int j=1;j<cols;j++)
		{
			this->SetItemText(k,j,_T(""));
		}
	}
	Invalidate();
}

int CGridCtrlSurvey::GetFilledRowCount()
{
	int rows = this->GetRowCount();
	int cols = this->GetColumnCount();
	for(int k=1;k<rows;k++)
	{
		for(int j=1;j<cols;j++)
		{
			CString dump = this->GetItemText(k,j);
			if(dump=="")
				return k;
		}
	}
	return rows;
}

