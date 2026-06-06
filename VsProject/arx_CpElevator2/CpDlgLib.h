#ifndef _CP_DLG_LIB_H_
#define _CP_DLG_LIB_H_

void	dlgSetWindowText(CDialog* pDlg,int nID,const TCHAR* text);	
void	dlgSetWindowText(CDialog* pDlg,int nID,CString& text);
CString dlgGetWindowText(CDialog* pDlg,int nID);
void	dlgEnableWindow(CDialog* pDlg,int nID,BOOL mode);
void	dlgComboSetCurSel(CDialog* pDlg,int nID,int cIndex);
void	dlgButtonSetCheck(CDialog* pDlg,int nID,BOOL mode);
void	dlgShowWindow(CDialog* pDlg,int nID,BOOL bCmdShow);
void	dlgMoveWindow(CDialog* pDlg,int nID,int dx,int dy);
double	dlgGetDoubleValue(CDialog* pDlg,int nID);
CString dlgColorToString(int color);
void	dlgSetLayerList(CDialog* pDlg,int nID,CString& style);
void	dlgSetLtypeList(CDialog* pDlg,int nID,CString& style);
void	dlgSetTextStyleList(CDialog* pDlg,int nID,CString& style);
void	dlgSetDimStyleList(CDialog* pDlg,int nID,CString& style);

#endif
