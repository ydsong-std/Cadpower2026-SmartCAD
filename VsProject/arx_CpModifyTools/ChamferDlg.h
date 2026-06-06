#pragma once

#include "resource.h"

// ChamferDlg dialog
struct ChamferDat
{
	double m_minAng;
	double m_maxAng;
	double m_w1;
	double m_w2;
	double m_len;

	ChamferDat(){
		m_minAng = 1;
		m_maxAng = 179;
		m_w1 = 0.0;
		m_w2 = 0.0;
		m_len = 0.0;
	}

	void Set(double mina, double maxa, double w1, double w2, double len){
		m_minAng = mina;
		m_maxAng = maxa;
		m_w1 = w1;
		m_w2 = w2;
		m_len = len;
	}

	void Set(ChamferDat& pdata){
		m_minAng = pdata.m_minAng;
		m_maxAng = pdata.m_maxAng;
		m_w1 = pdata.m_w1;
		m_w2 = pdata.m_w2;
		m_len = pdata.m_len;
	}
};

class ChamferDatList : public CList<ChamferDat*, ChamferDat*>
{
public:
	~ChamferDatList()
	{
		clear();
	}
	
	BOOL SetList(ChamferDatList& CfList)
	{
		if(CfList.GetCount() <= 0)
			return FALSE;
		
		clear();
		for(int in=0; in<CfList.GetCount(); in++)
		{
			ChamferDat* pData = CfList.GetData(in);
			if(pData){
				Append(pData->m_minAng, pData->m_maxAng, pData->m_w1, pData->m_w2, pData->m_len);
			}
		}

		return TRUE;
	}

	void Append(ChamferDat& pdata){
		ChamferDat* newdata = new ChamferDat;
		newdata->Set(pdata);
		AddTail(newdata);
	}
	
	void Append(double mina, double maxa, double w1, double w2, double len){
		ChamferDat* newdata = new ChamferDat;
		newdata->Set(mina, maxa, w1, w2, len);
		AddTail(newdata);
	}
	
	ChamferDat* GetData(long index){
		POSITION pos = this->FindIndex(index);
		return this->GetAt(pos);
	}

	void clear(){
		POSITION pos = GetHeadPosition();
		while(pos){
			ChamferDat* deldata = GetNext(pos);
			if(deldata)
				delete deldata;
		}
		RemoveAll();
	}
};

class ChamferDlg : public CDialog
{
	DECLARE_DYNAMIC(ChamferDlg)

public:
	ChamferDatList m_CFList;
	double m_InnerAng;
	double m_Cornerlen;
	double m_OptVal;

	BOOL m_OptUnit;
	BOOL m_ApLtscale;
	
	BOOL LoadCFList(CString sFilePath);
	BOOL SaveCFList(CString sFilePath);
	void initChamferLen();

	ChamferDlg(double InnerAng, CWnd* pParent = NULL);   // standard constructor
	virtual ~ChamferDlg();

	void SetWidth1Combo();
	void SetWidth2Combo();
	double GetChamferLen();

// Dialog Data
	enum { IDD = IDD_GAGAC };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
protected:
	virtual void OnOK();
public:
	afx_msg void OnCbnSelchangeCbWidth1();
	afx_msg void OnCbnSelchangeCbWidth2();
	afx_msg void OnBnClickedOptUnit();
	afx_msg void OnBnClickedOptUnit1();
	afx_msg void OnBnClickedChkLtscale();
};
