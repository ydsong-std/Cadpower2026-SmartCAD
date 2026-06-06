#pragma once

#include "resource.h"

class StdLayerPropDlg : public CDialog
{
	DECLARE_DYNAMIC(StdLayerPropDlg)

public:
	StdLayerPropDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~StdLayerPropDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LAYER_MGRPROP2_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
};
