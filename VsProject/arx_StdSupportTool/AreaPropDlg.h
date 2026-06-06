#pragma once
#include "resource.h"
#include "LegalityData.h"
#include "afxwin.h"
#include <map>

class CAreaPropDlg : public CDialog
{
	DECLARE_DYNAMIC(CAreaPropDlg)
public:
	CAreaPropDlg(CLegalityAreaOption& op);
	virtual ~CAreaPropDlg();

	enum { IDD = IDD_FLOOR_ATT_DLG };

public:
	int      m_nMultiBuild;
	int      m_buildStart;
	int      m_buildEnd;
	int      m_nMultiFloor;
	CString  m_levelStartCode;
	int      m_levelStartFloor;
	CString  m_levelEndCode;
	int      m_levelEndFloor;
	BOOL     m_bFloorArea;

	CLegalityAreaOption& m_option;

	CComboBox m_cmbStartFloor;
	CComboBox m_cmbEndFloor;
	CButton   m_floorArea;
	CButton   m_exceptArea;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()

private:
	int  GetCmbboxIndexOf(CComboBox* pCombo, CString item);
	void Update(BOOL bUpdateData);

	std::map<TCHAR, CString> m_levelMap;

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedChkBuilding();
	afx_msg void OnBnClickedChkFloor();
};
