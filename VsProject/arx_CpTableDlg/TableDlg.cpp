// TableDlg.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "TableDlg.h"
#include "afxtempl.h"

//#include "profilefunc.h"
////#include "cpReg.h"
//#include "CpVersion.h" // modified by lado


#define INIFILE _T("CPCFG.INI") // added by lado 

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTableDlg dialog

CTableDlg::CTableDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTableDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTableDlg)
	m_column_array = _T("1000*2");
	m_column_count = 2;
	m_column_height = 1000;
	m_count_check = TRUE;
	m_inner_line_width = 0.0;
	m_insert_method = 0;
	m_insert_x = 0.0;
	m_insert_y = 0.0;
	m_outer_line_width_check = FALSE;
	m_outer_line_width = 0.0;
	m_row_array = _T("1000, 2000, 3000, 1000*5");
	m_row_count = 10;
	m_row_width = 1000;
	m_space_check = TRUE;
	m_draw_base = 0;
	m_draw_align = 0;
	m_inner_line_width_check = FALSE;
	m_column_array_sum = 0.0;
	m_row_array_sum = 0.0;
	m_draw_align2 = 1;
	//}}AFX_DATA_INIT

	// begin-lado
	DWORD dwType = CEditEx::FT_DIGIT | CEditEx::FT_SPACE | CEditEx::FT_OTHER;
	LPTSTR filter = _T("*,");
	m_rowctrl.SetFilterType(dwType);
	m_rowctrl.SetOtherFilter(filter);
	m_columnctrl.SetFilterType(dwType);
	m_columnctrl.SetOtherFilter(filter);
	// end-lado
}

CTableDlg::~CTableDlg()
{
	m_column_list.RemoveAll();
	m_row_list.RemoveAll();
}

void CTableDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTableDlg)
	DDX_Control(pDX, IDC_ROW_ARRAY_E, m_rowctrl);
	DDX_Control(pDX, IDC_COLUMN_ARRAY_E, m_columnctrl);
	DDX_Text(pDX, IDC_COLUMN_ARRAY_E, m_column_array);
	DDX_Text(pDX, IDC_COLUMN_COUNT_E, m_column_count);
	DDX_Text(pDX, IDC_COLUMN_HEIGHT_E, m_column_height);
	DDX_Check(pDX, IDC_COUNT_CHECK, m_count_check);
	DDX_Text(pDX, IDC_INNER_LINE_WIDTH_EDIT, m_inner_line_width);
	DDX_Radio(pDX, IDC_INSERT_METHOD_RADIO1, m_insert_method);
	DDX_Text(pDX, IDC_INSERT_X_EDIT, m_insert_x);
	DDX_Text(pDX, IDC_INSERT_Y_EDIT, m_insert_y);
	DDX_Check(pDX, IDC_OUTER_LINE_WIDTH_CHECK, m_outer_line_width_check);
	DDX_Text(pDX, IDC_OUTER_LINE_WIDTH_EDIT, m_outer_line_width);
	DDX_Text(pDX, IDC_ROW_ARRAY_E, m_row_array);
	DDX_Text(pDX, IDC_ROW_COUNT_E, m_row_count);
	DDX_Text(pDX, IDC_ROW_WIDTH_E, m_row_width);
	DDX_Check(pDX, IDC_SPACE_CHECK, m_space_check);
	DDX_Radio(pDX, IDC_DRAW_BASE_R1, m_draw_base);
	DDX_CBIndex(pDX, IDC_DRAW_ALIGN_COMBO, m_draw_align);
	DDX_Check(pDX, IDC_INNER_LINE_WIDTH_CHECK, m_inner_line_width_check);
	DDX_Text(pDX, IDC_COLUMN_ARRAY_SUM, m_column_array_sum);
	DDX_Text(pDX, IDC_ROW_ARRAY_SUM, m_row_array_sum);
	DDX_CBIndex(pDX, IDC_DRAW_ALIGN_COMBO_2, m_draw_align2);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTableDlg, CDialog)
	//{{AFX_MSG_MAP(CTableDlg)
	ON_BN_CLICKED(IDC_DRAW_BASE_R1, OnDrawBaseR1)
	ON_BN_CLICKED(IDC_DRAW_BASE_R2, OnDrawBaseR2)
	ON_BN_CLICKED(IDC_INSERT_METHOD_RADIO1, OnInsertMethodRadio1)
	ON_BN_CLICKED(IDC_INSERT_METHOD_RADIO2, OnInsertMethodRadio2)
	ON_EN_KILLFOCUS(IDC_COLUMN_ARRAY_E, OnKillfocusColumnArrayE)
	ON_EN_KILLFOCUS(IDC_ROW_ARRAY_E, OnKillfocusRowArrayE)
	ON_BN_CLICKED(IDC_COUNT_CHECK, OnCountCheck)
	ON_BN_CLICKED(IDC_SPACE_CHECK, OnSpaceCheck)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTableDlg message handlers

void CTableDlg::OnOK() 
{
	CString column, row;

	UpdateData(true);

	CWnd *pWnd = GetFocus();
	if (pWnd == GetDlgItem(IDOK)) {
		switch (m_draw_base) {
		case 0 :
			if (!SumRow()) {
				RowErrorMsg();
				return;
			} else UpdateData(false);
			if (!SumColumn()) {
				ColumnErrorMsg();
				return;
			} else UpdateData(false);

			if (m_column_array_sum <= 0 || m_row_array_sum <= 0) {
				CWnd::MessageBox(_T("최소 한개씩 값은 입력이 되어야 합니다."),  
					_T("표 만들기"), MB_OK | MB_ICONSTOP); 
				return;
			}
			break;
		case 1 :
			if (m_count_check && m_column_count <= 0 && m_row_count <= 0) {
				CWnd::MessageBox(_T("갯수가 1이상 이어야 합니다."),  
					_T("표 만들기"), MB_OK | MB_ICONSTOP); 
				return;
			}
			if (m_space_check && m_column_height <= 0 && m_row_width <= 0) {
				CWnd::MessageBox(_T("높이나 너비가 0이거나 음수일수는 없습니다."),  
					_T("표 만들기"), MB_OK | MB_ICONSTOP); 
				return;
			}
			break;
		}
		if ((m_inner_line_width_check && m_inner_line_width < 0) ||
			(m_outer_line_width_check && m_outer_line_width < 0)) {
			CWnd::MessageBox(_T("폭이 음수일수 없습니다."), 
					_T("표 만들기"), MB_OK | MB_ICONSTOP); 
			return;
		}
		SaveProfile();
		CDialog::OnOK();
	} else if (pWnd == GetDlgItem(IDC_COLUMN_ARRAY_E)) {
		if (!SumColumn()) ColumnErrorMsg();
		else UpdateData(false);
	} else if (pWnd == GetDlgItem(IDC_ROW_ARRAY_E)) {
		if (!SumRow()) RowErrorMsg();
		else UpdateData(false);
	}
}

BOOL CTableDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	LoadProfile();
	UpdateData(false);
	SumColumn();
	SumRow();
	if (m_insert_method == 0) {
		m_count_check = TRUE;
		m_space_check = TRUE;
	}
	BtnStatus();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTableDlg::BtnStatus()
{
	GetDlgItem(IDC_COLUMN_ARRAY_E)->EnableWindow(!m_draw_base);
	GetDlgItem(IDC_ROW_ARRAY_E)->EnableWindow(!m_draw_base);
	GetDlgItem(IDC_COLUMN_COUNT_E)->EnableWindow(m_draw_base);
	GetDlgItem(IDC_COLUMN_HEIGHT_E)->EnableWindow(m_draw_base);
	GetDlgItem(IDC_ROW_COUNT_E)->EnableWindow(m_draw_base);
	GetDlgItem(IDC_ROW_WIDTH_E)->EnableWindow(m_draw_base);
	GetDlgItem(IDC_COUNT_CHECK)->EnableWindow(m_draw_base);
	GetDlgItem(IDC_SPACE_CHECK)->EnableWindow(m_draw_base);
	GetDlgItem(IDC_INSERT_X_EDIT)->EnableWindow(!m_insert_method);
	GetDlgItem(IDC_INSERT_Y_EDIT)->EnableWindow(!m_insert_method);
	GetDlgItem(IDC_DRAW_ALIGN_COMBO)->EnableWindow(m_insert_method);
	GetDlgItem(IDC_DRAW_ALIGN_COMBO_2)->EnableWindow(m_insert_method);
}

void CTableDlg::OnDrawBaseR1() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	BtnStatus();
}

void CTableDlg::OnDrawBaseR2() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	BtnStatus();
}

void CTableDlg::OnInsertMethodRadio1() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	if (m_insert_method == 0) {
		m_count_check = TRUE;
		m_space_check = TRUE;
		UpdateData(false);
	}
	BtnStatus();
}

void CTableDlg::OnInsertMethodRadio2() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	BtnStatus();
}

BOOL CTableDlg::SumColumn()
{
	UpdateData(true);
	if (m_column_array.IsEmpty()) {
		m_column_array_sum = 0.0;
		UpdateData(false);
		return TRUE;
	}
	BOOL status = StrFilter(m_column_array, m_column_array_sum, m_column_list);
	return status;
}

BOOL CTableDlg::SumRow()
{
	UpdateData(true);
	if (m_row_array.IsEmpty()) {
		m_row_array_sum = 0.0;
		UpdateData(false);
		return TRUE;
	}
	BOOL status = StrFilter(m_row_array, m_row_array_sum, m_row_list);

	return status;
}

BOOL CTableDlg::StrFilter(CString _STR, double &data, CList<_NumBuf*, _NumBuf*> &DL)
{
	TCHAR *str = _STR.GetBuffer(_STR.GetLength()); 
	TCHAR word[15]; 
	int index;
	_NumBuf *NB = NULL;
	double bufdata;
	bool mul;

	DL.RemoveAll();
	//숫자 및 수식 추출 작업
	index = 0;
	word[0] = _T('\0'); 
	while (*str) {
		if (*str >= _T('0') && *str <= _T('9')) { 
			word[index] = *str;
			index++;
		} else {
			word[index] = _T('\0'); 
			if (word[0]) {
				NB = new(_NumBuf);
				NB->type = 0;
				NB->data = _tstof(word);
				DL.AddHead(NB);
			}
			if (*str == _T('*')) { 
				NB = new(_NumBuf);
				NB->type = 1;
				DL.AddHead(NB);
			}
			index = 0;
			word[0] = _T('\0'); 
		}
		str++;
	}
	word[index] = _T('\0'); 
	if (word[0]) { //Last Data
		NB = new(_NumBuf);
		NB->type = 0;
		NB->data = _tstof(word);
		DL.AddHead(NB);
	}

	//합산 작업
	data = 0;
	if (!DL.GetCount()) return true;
	POSITION pos=DL.GetHeadPosition();
	mul = false;
	bufdata = -1;
	while (pos) {
		NB = (_NumBuf *)DL.GetNext(pos);
		if (NB->type == 1) {
			if (mul) 
				return false; //연산자 중복
			mul = true; //연산자 등장
			if (bufdata == -1) 
				return false; //앞에 숫자 없음. 수식 오류
		} else if (bufdata != -1) {
			if (mul) {
				data += bufdata*NB->data;
				bufdata = -1;
				mul = false;
			} else {
				data += bufdata;
				bufdata = NB->data;
			}
		} else bufdata = NB->data;
	}
	if (bufdata != -1) {
		if (mul) return false; //수식이 끝나지 않았음.
		data += bufdata;
	}
	return true;
}

void CTableDlg::OnKillfocusColumnArrayE() 
{
	if (!SumColumn()) m_column_array_sum = -1;
	UpdateData(false);
}

void CTableDlg::OnKillfocusRowArrayE() 
{
	if (!SumRow()) m_row_array_sum = -1;
	UpdateData(false);
}

//꺼지는 경우 다른 하나도 꺼져 있을경우 다른 하나를 킨다.
//항상 하나는 켜지게 한다.
void CTableDlg::OnCountCheck() 
{
	UpdateData(true);
	if (!m_count_check || !m_space_check) { //둘장 하나라도 꺼지면 입력방법 고정
		m_insert_method = 1;
		UpdateData(false);
		BtnStatus();
	}
	if (m_count_check || m_space_check) return;
	CButton *pBtn = (CButton *)GetDlgItem(IDC_SPACE_CHECK);
	if (!m_count_check && !m_space_check)
		pBtn->SetCheck(1);
}

//꺼지는 경우 다른 하나도 꺼져 있을경우 다른 하나를 킨다.
//항상 하나는 켜지게 한다.
void CTableDlg::OnSpaceCheck() 
{
	UpdateData(true);
	if (!m_count_check || !m_space_check) { //둘장 하나라도 꺼지면 입력방법 고정
		m_insert_method = 1;
		UpdateData(false);
		BtnStatus();
	}
	if (m_count_check || m_space_check) return;
	CButton *pBtn = (CButton *)GetDlgItem(IDC_COUNT_CHECK); 
	if (!m_count_check && !m_space_check)
		pBtn->SetCheck(1);
}

void CTableDlg::RowErrorMsg()
{
	CString msg;
	msg = _T("수식이 잘못 되었습니다.");
	msg +=_T("\n예)200,300*2,150,500");
	//AfxMessageBox(msg, MB_ICONSTOP);
	CWnd::MessageBox(msg, _T("표 만들기"), MB_OK | MB_ICONSTOP); 
	m_rowctrl.SetFocus();
	m_rowctrl.SetSel(0, -1);
}

void CTableDlg::ColumnErrorMsg()
{
	CString msg;
	msg = _T("수식이 잘못 되었습니다.");
	msg +=_T("\n예)200,300*2,150,500");
	//AfxMessageBox(msg, MB_ICONSTOP);
	CWnd::MessageBox(msg, _T("표 만들기"), MB_OK | MB_ICONSTOP); 
	m_columnctrl.SetFocus();
	m_columnctrl.SetSel(0, -1);
}


void CTableDlg::SaveProfile()
{
	//CString inifile = _GetINIDlgFile();
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
//	if (inifile.Right(1) != "\\") inifile += "\\";
//	inifile = "Info\\" + _GetDlgInfoFile();
	CString inifile = acpxDataLocation(8) + _T("\\") + INIFILE; // modified by lado 
	TCHAR section[50] = _T("TABLEDLG"); 

	_SavePro(section, _T("COLUMN_ARRAY"), m_column_array, inifile); // "" 
	_SavePro(section, _T("ROW_ARRAY"), m_row_array, inifile);	// ""  
	_SavePro(section, _T("COLUMN_COUNT"), m_column_count, inifile); // 1  
	_SavePro(section, _T("COLUMN_HEIGHT"), m_column_height, inifile); // = 0.5;  
	_SavePro(section, _T("COUNT_CHECK"), m_count_check, inifile); // = TRUE;   
	_SavePro(section, _T("INNER_LINE_WIDTH"), m_inner_line_width, inifile); // = 0.0;   
	_SavePro(section, _T("INSERT_METHOD"), m_insert_method, inifile);// = 0;   
	_SavePro(section, _T("INSERT_X"), m_insert_x, inifile); // = 0.0;  
	_SavePro(section, _T("INSERT_Y"), m_insert_y, inifile); // = 0.0;  
	_SavePro(section, _T("OUTER_LINE_WIDTH_CHECK"), m_outer_line_width_check, inifile);// = FALSE;   
	_SavePro(section, _T("OUTER_LINE_WIDTH"), m_outer_line_width, inifile);// = 0.0;  
	_SavePro(section, _T("ROW_COUNT"), m_row_count, inifile); // = 1;   
	_SavePro(section, _T("ROW_WIDTH"), m_row_width, inifile); // = 0.5;  
	_SavePro(section, _T("SPACE_CHECK"), m_space_check, inifile);// = TRUE;   
	_SavePro(section, _T("DRAW_BASE"), m_draw_base, inifile); // = 0;  
	_SavePro(section, _T("DRAW_ALIGN"), m_draw_align, inifile);// = 0;  
	_SavePro(section, _T("INNER_LINE_WIDTH_CHECK"), m_inner_line_width_check, inifile);// = FALSE;  
	_SavePro(section, _T("DRAW_ALIGN2"), m_draw_align2, inifile);// = 1;  
}

void CTableDlg::LoadProfile()
{
	//CString inifile = _GetINIDlgFile();
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
//	if (inifile.Right(1) != "\\") inifile += "\\";
//	inifile = "Info\\" + _GetDlgInfoFile();
	CString inifile = acpxDataLocation(8) + _T("\\") + INIFILE; // modified by lado  
	TCHAR section[50] = _T("TABLEDLG");  

	_LoadPro(section, _T("COLUMN_ARRAY"), m_column_array, m_column_array, inifile); // ""  
	_LoadPro(section, _T("ROW_ARRAY"), m_row_array, m_row_array, inifile);	// ""  
	_LoadPro(section, _T("COLUMN_COUNT"), m_column_count, m_column_count, inifile); // 1  
	_LoadPro(section, _T("COLUMN_HEIGHT"), m_column_height, m_column_height, inifile); // = 0.5;  
	_LoadPro(section, _T("COUNT_CHECK"), m_count_check, m_count_check, inifile); // = TRUE;  
	_LoadPro(section, _T("INNER_LINE_WIDTH"), m_inner_line_width, m_inner_line_width, inifile); // = 0.0;  
	_LoadPro(section, _T("INSERT_METHOD"), m_insert_method, m_insert_method, inifile);// = 0;  
	_LoadPro(section, _T("INSERT_X"), m_insert_x, m_insert_x, inifile); // = 0.0;  
	_LoadPro(section, _T("INSERT_Y"), m_insert_y, m_insert_y, inifile); // = 0.0;  
	_LoadPro(section, _T("OUTER_LINE_WIDTH_CHECK"), m_outer_line_width_check, m_outer_line_width_check, inifile);// = FALSE; 
	_LoadPro(section, _T("OUTER_LINE_WIDTH"), m_outer_line_width, m_outer_line_width, inifile);// = 0.0; 
	_LoadPro(section, _T("ROW_COUNT"), m_row_count, m_row_count, inifile); // = 1; 
	_LoadPro(section, _T("ROW_WIDTH"), m_row_width, m_row_width, inifile); // = 0.5; 
	_LoadPro(section, _T("SPACE_CHECK"), m_space_check, m_space_check, inifile);// = TRUE; 
	_LoadPro(section, _T("DRAW_BASE"), m_draw_base, m_draw_base, inifile); // = 0; 
	_LoadPro(section, _T("DRAW_ALIGN"), m_draw_align, m_draw_align, inifile);// = 0; 
	_LoadPro(section, _T("INNER_LINE_WIDTH_CHECK"), m_inner_line_width_check, m_inner_line_width_check, inifile);// = FALSE; 
	_LoadPro(section, _T("DRAW_ALIGN2"), m_draw_align2, m_draw_align2, inifile);// = 1; 
}
