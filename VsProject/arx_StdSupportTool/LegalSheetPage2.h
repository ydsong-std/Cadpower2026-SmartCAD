#pragma once
#include "resource.h"

class CLegalSheetPage2 : public CPropertyPage
{
	DECLARE_DYNAMIC(CLegalSheetPage2)

public:
	CLegalSheetPage2(CStdSheetData*);
	virtual ~CLegalSheetPage2();

	enum { IDD = IDD_SPROP_DLG2 };

	void     LoadDefaultValue();

	CString  GetChk1()       const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_CHK1,strTemp); return strTemp; }
	CString  GetChk2()       const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_CHK2,strTemp); return strTemp; }
	CString  GetDrawn()      const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_DRAWN,strTemp); return strTemp; }
	CString  GetConsultant() const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_CONSULTANT,strTemp); return strTemp; }
	CString  GetDWGTitle()   const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_DWGTITLE,strTemp); return strTemp; }
	CString  GetScale()      const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_SCALE,strTemp); return strTemp; }
	CString  GetSheetNum()   const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_SHEETNUM,strTemp); return strTemp; }
	CString  GetDWGNum()     const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_DWGNUM,strTemp); return strTemp; }

	void     SetText(int nID, CString strText) { SetDlgItemText(nID,strText); }
private:
	CStdSheetData* m_pSData;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnSetActive();
	virtual BOOL OnWizardFinish();
	virtual BOOL OnInitDialog();
};
