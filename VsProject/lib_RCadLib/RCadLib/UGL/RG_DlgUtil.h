#ifndef __RG_DLGUTIL_
#define __RG_DLGUTIL_


void rg_SetDlgData(CWnd* pWnd, int id, double rval, int iDigit=0, UNITS* pUnits=NULL);

void rg_SetDlgData(CWnd* pWnd, int id, LPCTSTR str);

BOOL rg_HasCombo(CWnd* pWnd, int id, LPCTSTR str);

void rg_SetCombo(CWnd* pWnd, int id, LPCTSTR str);

void rg_SetCombo(CWnd* pWnd, int id, double rval, int iDigit=0, UNITS* pUnits=NULL);
	// sformat = "%d단계"
void rg_SetComboEnum(CWnd* pWnd, int id, int start, int end, LPCTSTR sformat);

void rg_SetComboEnum(CWnd* pWnd, int id, int start, int end, int offset, LPCTSTR sformat);

void rg_SetComboList(CWnd* pWnd, int id, RgStringArray* pList=NULL, BOOL bInit=true);
	// index번째 선택
void rg_SetComboIndex(CWnd* pWnd, int id, int index);
	// index번째 선택
void rg_DeleteAllCombo(CWnd* pWnd, int id);


BOOL rg_GetDlgData(CWnd* pWnd, int id, int& ival);

BOOL rg_GetDlgData(CWnd* pWnd, int id, double& rval, UNITS* pUnits=NULL);

BOOL rg_GetDlgData(CWnd* pWnd, int id, CString& sval);

BOOL rg_GetDlgData(CWnd* pWnd, int id, RgStringArray& slist);

BOOL rg_GetDlgData(CComboBox* pCombo, double& rval, UNITS* pUnits=NULL);

BOOL rg_GetCombo(CWnd* pWnd, int id, CString& sval);

BOOL rg_GetCombo(CWnd* pWnd, int id, int& ival);

int rg_GetComboIndex(CWnd* pWnd, int id);

void rg_GetListCtrl(CListCtrl* pListCtrl, int isub, RgStringArray& slist);


void rg_SetTabInsert(CWnd* pWnd, int id, int index, LPCTSTR sString); 


void rg_SetButtonCheck(CWnd* pWnd, int id, int check);

BOOL rg_GetButtonCheck(CWnd* pWnd, int id, int* pCheck, int value=1);


void rg_MoveControl(CWnd* pWnd, int x, int y, int width=-1, int height=-1);

void rg_OffsetControl(CWnd* pParent, int id, int offX=0, int offY=0);

#endif