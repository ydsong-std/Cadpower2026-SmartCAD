#pragma once

// 구현 목표, 손쉽고, 간단한 설정이 모티브...
// 리스트에서 클릭전환시.. 값이 저장이된다..

#include "resource.h"

// OsnapSetDlg 대화 상자입니다.

class OsnapSetDlg : public CDialog
{
	DECLARE_DYNAMIC(OsnapSetDlg)

public:
	enum OsMode
	{
		// kNone	= 0,	// 없음
		kEnd	= 1,		// 끝점
		kMid	= 2,		// 중간점
		kCen	= 4,	    // 중심
		kNode	= 8,	    // 노드
		kQuad	= 16,	    // 사분점
		kInt	= 32,	    // 교차점
		kIns	= 64,	    // 삽입점
		kPerp	= 128,		// 수직
		kTan	= 256,		// 접점
		kNear	= 512,		// 근처
		// kClear = 1024,   // 모든 객체 스냅 지우기..
		kApint	= 2048,		// 가상교차점
		kExt	= 4096,		// 연장  14및 LT 사용 불가
		kPar	= 8192,		// 평행  14및 LT 사용 불가
		kBITALL = kEnd | kMid | kCen | kNode | kQuad | kInt | kIns | kPerp | kTan | kNear | kApint | kExt | kPar ,
		kMODEOFF= 16384		// 오스냅 모드 끄기, LT도 가능. (비트가 있을때. 꺼져 있는상태)
	};

	OsnapSetDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~OsnapSetDlg();

	static	BOOL OsnapSet(int nIndex);

private:
	void	LoadProfile(BOOL bLoad = TRUE);	
	int		m_nSelection;

// 대화 상자 데이터입니다.
	enum { IDD = IDD_OSS_DIALOG };
	CListBox	m_List;
	CButtonST	m_btnBitmap[13];

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual void OnOK();
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedOssSelall();
	afx_msg void OnBnClickedOssUnselall();
	afx_msg void OnLbnSelchangeOssList();
public:
	afx_msg void OnLbnDblclkOssList();
};
