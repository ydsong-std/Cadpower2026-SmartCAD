#pragma once
#include "resource.h"

class CLegalSheetPage1 : public CPropertyPage
{
	DECLARE_DYNAMIC(CLegalSheetPage1)

public:
	CLegalSheetPage1(CStdSheetData*);
	virtual ~CLegalSheetPage1();

	enum { IDD = IDD_SPROP_DLG1 };

	void     LoadDefaultValue();

	CString  GetPrjName()    const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_PRJNAME,strTemp); return strTemp;	}
	CString  GetPrjCode()    const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_PRJCODE,strTemp);	return strTemp;	}
	CString  GetSubject()    const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_SUBJECT,strTemp);	return strTemp;	}
	CString  GetPhase()      const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_PHASE,strTemp);	return strTemp; }
	CString  GetClient()     const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_CLIENT,strTemp);	return strTemp; }
	CString  GetOffice()     const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_OFFICE,strTemp);	return strTemp; }
	CString  GetAppClient()  const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_APPCLIENT,strTemp); return strTemp; }
	CString  GetApproved()   const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_APPROVED,strTemp); return strTemp; }
	CString  GetAppDate()    const { CString strTemp = _T(""); GetDlgItemText(IDC_EDT_APPDATE,strTemp);	return strTemp;	}

	void     SetText(int nID, CString strString) { SetDlgItemText(nID,strString); }
private:
	CStdSheetData* m_pSData;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnSetActive();
	virtual LRESULT OnWizardNext();
	virtual BOOL OnInitDialog();
};
