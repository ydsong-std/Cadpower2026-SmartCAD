// DwgViewDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "DwgViewDlg.h"


//#include "ShowPoint.h"		


static CRect RectDlg(0,0,0,0);

void showRectang(const ads_point pt1, const ads_point pt3, int clr, int hi)
{
	ads_point pt2, pt4;
	pt2[0] = pt3[0];
	pt2[1] = pt1[1];
	pt4[0] = pt1[0];
	pt4[1] = pt3[1];
	ads_grdraw(pt1, pt2, clr, hi);
	ads_grdraw(pt2, pt3, clr, hi);
	ads_grdraw(pt3, pt4, clr, hi);
	ads_grdraw(pt4, pt1, clr, hi);
	//	ads_command(RTSTR, "'_pan", RTSTR, "\\", 0);
}

void showPoint(const ads_point pnt, int clr, int hi)
{
	ads_point pt1, pt2, pt3, pt4;
	double size;
	struct resbuf view;
	if(ads_getvar(_T("viewsize"), &view)!=RTNORM)  // Unicode 2006.05	
		view.resval.rreal = 297.0;
	size = view.resval.rreal / 80.0;

	pt1[0] = pnt[0] - size;
	pt1[1] = pnt[1] + size;
	pt2[0] = pnt[0] + size;
	pt2[1] = pnt[1] + size;
	pt3[0] = pnt[0] + size;
	pt3[1] = pnt[1] - size;
	pt4[0] = pnt[0] - size;
	pt4[1] = pnt[1] - size;

	ads_grdraw(pt1, pt3, clr, hi);
	ads_grdraw(pt2, pt4, clr, hi);
	//	ads_command(RTSTR, "'_pan", RTSTR, "\\", 0);
}

void ZoomView(ads_point pt, double width, double height)
{
	AcDbViewTableRecord view;
	struct resbuf rb;
	struct resbuf wcs, dcs, ccs; // acedTrans coord system flags
	ads_point vpDir;
	ads_point ptmax;
	AcGeVector3d viewDir;
	AcGePoint2d cenPt;
	ads_real lenslength, viewtwist, frontz, backz;
	ads_point target;
	int /*viewmode,*/tilemode, cvport; // Get window to zoom to:
	double mgnf = width > height ? width : height;

	wcs.restype = RTSHORT; // WORLD coord system flag
	wcs.resval.rint = 0;
	ccs.restype = RTSHORT; // CURRENT coord system flag
	ccs.resval.rint = 1;
	dcs.restype = RTSHORT; // DEVICE coord system flag
	dcs.resval.rint = 2; // Get the 'VPOINT' direction vector

	acedGetVar(_T("VIEWDIR"), &rb);
	acedTrans(rb.resval.rpoint, &ccs, &wcs, 0, vpDir);
	viewDir.set(vpDir[X], vpDir[Y], vpDir[Z]);
	acedTrans(pt, &ccs, &dcs, 0, ptmax);

	// set center point of view
	cenPt[X] = ptmax[X];
	cenPt[Y] = ptmax[Y];
	view.setCenterPoint(cenPt);
	view.setHeight(mgnf*1.2);
	view.setWidth(mgnf*1.2);
	view.setViewDirection(viewDir);

	// get and set other properties
	acedGetVar(_T("LENSLENGTH"), &rb);
	lenslength = rb.resval.rreal;
	view.setLensLength(lenslength);

	acedGetVar(_T("VIEWTWIST"), &rb);
	viewtwist = rb.resval.rreal;
	view.setViewTwist(viewtwist);

	acedGetVar(_T("FRONTZ"), &rb);
	frontz = rb.resval.rreal;

	acedGetVar(_T("BACKZ"), &rb);
	backz = rb.resval.rreal;

	view.setPerspectiveEnabled(false);
	view.setFrontClipEnabled(false);
	view.setBackClipEnabled(false);
	view.setFrontClipAtEye(false);

	acedGetVar(_T("TILEMODE"), &rb);
	tilemode = rb.resval.rint;

	acedGetVar(_T("CVPORT"), &rb);
	cvport = rb.resval.rint;

	// Paperspace flag
	bool paperspace = ((tilemode == 0) && (cvport == 1)) ? Adesk::kTrue :Adesk::kFalse;
	view.setIsPaperspaceView(paperspace);
	if (Adesk::kFalse == paperspace) {
		view.setFrontClipDistance(frontz);
		view.setBackClipDistance(backz);
	}
	else {
		view.setFrontClipDistance(0.0);
		view.setBackClipDistance(0.0);
	}

	acedGetVar(_T("TARGET"), &rb);
	acedTrans(rb.resval.rpoint, &ccs, &wcs, 0, target);
	view.setTarget(AcGePoint3d(target[X], target[Y], target[Z]));

	// update view
	acedSetCurrentView( &view, NULL );
}

// DwgViewDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(DwgViewDlg, CDialog)
DwgViewDlg::DwgViewDlg(CWnd* pParent /*=NULL*/)
	: CDialog(DwgViewDlg::IDD, pParent)
{
}

DwgViewDlg::~DwgViewDlg()
{
}

void DwgViewDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_VIEW, m_ListView);	
}


BEGIN_MESSAGE_MAP(DwgViewDlg, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_VIEW_UP, OnBnClickedButtonViewUp)
	ON_BN_CLICKED(IDC_BUTTON_VIEW_DOWN, OnBnClickedButtonViewDown)
	ON_BN_CLICKED(IDC_BUTTON_VIEW_ADD, OnBnClickedButtonViewAdd)
	ON_BN_CLICKED(IDC_BUTTON_VIEW_DEL, OnBnClickedButtonViewDel)
	ON_BN_CLICKED(IDC_BUTTON_VIEW_SHOW, OnBnClickedButtonViewShow)
	ON_LBN_DBLCLK(IDC_LIST_VIEW, &DwgViewDlg::OnLbnDblclkListView)
END_MESSAGE_MAP()


// DwgViewDlg 메시지 처리기입니다.
void DwgViewDlg::LoadDwgViewData()
{
	if(acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite)!=Acad::eOk)		return;
	AcDbDatabase* pDb = acdbHostApplicationServices()->workingDatabase();

	AcDbViewTable* pTbl;
	if(pDb->getViewTable(pTbl, AcDb::kForWrite)!=Acad::eOk)	return;

	AcDbViewTableIterator* pIter;
	pTbl->newIterator(pIter);
	pTbl->close();

	m_ListView.ResetContent();
	for (;!pIter->done();pIter->step())
	{
		AcDbViewTableRecord* pRec = NULL;
		if (pIter->getRecord(pRec, AcDb::kForWrite)==Acad::eOk)
		{
			const TCHAR* pBuf = NULL;  // Unicode 2006.05	
			if (pRec->getName(pBuf)==Acad::eOk)	
			{
				CString strName(pBuf);
				if (strName.Find(STRING_POWER_PLOT_VIEW_TAG)!=-1)
				{
					ViewItem* pItem = new ViewItem;
					AcGePoint2d ptCen(pRec->centerPoint().x, pRec->centerPoint().y);
					AcGeVector2d vec(pRec->width(), pRec->height());
					vec/=2;
					AcGePoint2d lf(ptCen-vec);
					AcGePoint2d ur(ptCen+vec);

					pItem->dLowerLeftX = lf.x;
					pItem->dLowerLeftY = lf.y;
					pItem->dUpperRightX = ur.x;
					pItem->dUpperRightY = ur.y;

					int nPos = m_ListView.AddString(pBuf);
					m_ListView.SetItemData(nPos, (DWORD_PTR)pItem);
				}					
			}
			pRec->close();
		}
	}
	delete pIter;

	acDocManager->unlockDocument(acDocManager->curDocument());
}

void DwgViewDlg::SaveDwgViewData()
{
	if(acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite)!=Acad::eOk)		return;
	AcDbDatabase* pDb = acdbHostApplicationServices()->workingDatabase();

	int nCount = m_ListView.GetCount();
	for (int i=0;i<nCount;i++)
	{
		CString strViewName;
		strViewName.Format(_T("%s_%0.3d"), STRING_POWER_PLOT_VIEW_TAG, i+1);  // Unicode 2006.05	
		ViewItem* pItem = (ViewItem*)m_ListView.GetItemData(i);

		AcGePoint2d lf(pItem->dLowerLeftX, pItem->dLowerLeftY);
		AcGePoint2d ur(pItem->dUpperRightX, pItem->dUpperRightY);
		AcGeVector2d vec(ur-lf);

		AcDbViewTable* pTbl;
		if(pDb->getViewTable(pTbl, AcDb::kForWrite)!=Acad::eOk)	break;

		AcDbViewTableRecord* pRec = NULL;
		if (pTbl->has(strViewName))
		{
			pTbl->getAt(strViewName, pRec, AcDb::kForWrite);
			pRec->setCenterPoint(lf + vec/2);
			pRec->setWidth(vec.x);
			pRec->setHeight(vec.y);
		}
		else
		{
			pRec = new AcDbViewTableRecord;
			pRec->setName(strViewName);
			pRec->setCenterPoint(lf + vec/2);
			pRec->setWidth(vec.x);
			pRec->setHeight(vec.y);
			pTbl->add(pRec);			
		}
		pRec->close();
		pTbl->close();

		if(pItem){
			delete pItem;	
			m_ListView.SetItemData(i, NULL);
		}
	}

	acDocManager->unlockDocument(acDocManager->curDocument());
}

void DwgViewDlg::ShowView(LPCTSTR lpszViewName)
{
	EndDialog(IDC_BUTTON_VIEW_ADD);

	if(acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite)!=Acad::eOk)		return;
	AcDbDatabase* pDb = acdbHostApplicationServices()->workingDatabase();

	AcDbViewTable* pTbl;
	if(pDb->getViewTable(pTbl, AcDb::kForWrite)!=Acad::eOk)	return;

	AcDbViewTableRecord* pRec = NULL;
	if (pTbl->has(lpszViewName))
	{
		pTbl->getAt(lpszViewName, pRec, AcDb::kForWrite);
		
		double vWidth = pRec->width();
		double vHeight = pRec->height();
		AcGePoint2d CenPt = pRec->centerPoint();

		ads_point pt, p1, p2;
		pt[0] = pt[1] = pt[2] = 0;
		p1[0] = p1[1] = p1[2] = 0;
		p2[0] = p2[1] = p2[2] = 0;

		pt[0] = CenPt.x; pt[1] = CenPt.y;
		p1[0] = CenPt.x-(vWidth/2.); p1[1] = CenPt.y-(vHeight/2.);
		p2[0] = CenPt.x+(vWidth/2.); p2[1] = CenPt.y+(vHeight/2.);

		ZoomView(pt, vWidth, vHeight);
		showRectang(p1, p2, 6, 1);
		showPoint(p1, 6, 0);
		showPoint(p2, 6, 0);
		pRec->close();
	}
	pTbl->close();

	acDocManager->unlockDocument(acDocManager->curDocument());
}

BOOL DwgViewDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.11.1 --// 아이콘 추가.

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	LoadDwgViewData();

	CpCoVariable vl(_T("View\\DlgRectL"));  // Unicode 2006.05	
	RectDlg.left = (vl.Type()==CpCoVariable::VTINT)?(int)vl:0;
	CpCoVariable vt(_T("View\\DlgRectT"));  // Unicode 2006.05	
	RectDlg.top = (vt.Type()==CpCoVariable::VTINT)?(int)vt:0;
	//CpCoVariable vr("View\\DlgRectR");	//-- by iknow... 2005.11.3 --//
	//RectDlg.right = (vr.Type()==CpCoVariable::VTINT)?(int)vr:0;
	//CpCoVariable vb("View\\DlgRectB");
	//RectDlg.bottom = (vb.Type()==CpCoVariable::VTINT)?(int)vb:0;
	if (RectDlg.right!=0)
	{
		MoveWindow(RectDlg, TRUE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL DwgViewDlg::DestroyWindow()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	GetWindowRect(RectDlg);	
	CpCoVariable vl(_T("View\\DlgRectL"));  // Unicode 2006.05	
	vl = RectDlg.left;
	CpCoVariable vt(_T("View\\DlgRectT"));  // Unicode 2006.05	
	vt = RectDlg.top;
	//CpCoVariable vr("View\\DlgRectR");	//-- by iknow... 2005.11.3 --//
	//vr = RectDlg.right;
	//CpCoVariable vb("View\\DlgRectB");
	//vb = RectDlg.bottom;
	
	// 아이템 데이터 해제....
	int i = 0;
	int nCount = m_ListView.GetCount();
	for (i=0;i<nCount;i++)
	{
		ViewItem* pItem = (ViewItem*)m_ListView.GetItemData(i);	
		if(pItem)	
			delete pItem;
	}

	for(i=0; i<nCount; i++)
		m_ListView.DeleteString(i);
	
	return CDialog::DestroyWindow();
}

void DwgViewDlg::OnBnClickedButtonViewShow()
{
	//ryu code (2009.04.01) : 선택 뷰 보기 추가
	int nPos = m_ListView.GetCurSel();
	if (nPos<0)		return;

	CString strName;
	m_ListView.GetText(nPos, strName);	
	ShowView(strName);
}

void DwgViewDlg::OnLbnDblclkListView()
{
	OnBnClickedButtonViewShow();
}

void DwgViewDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	SaveDwgViewData();

	//-- by iknow... 2005.12.12 --//
	// 저장않고 진행하는 경우가 많다는 요청에 의해, 확인버튼시 뷰데이터 저장하도록 수정.
	icedPostCommand(_T("QSAVE"));  // Unicode 2006.05	

	EndDialog(IDOK);

	CDialog::OnOK();
}

void DwgViewDlg::OnCancel()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	EndDialog(IDCANCEL);

	CDialog::OnCancel();
}

void DwgViewDlg::OnBnClickedButtonViewUp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nPos = m_ListView.GetCurSel();
	if (nPos<1)		return;

	CString strName;
	m_ListView.GetText(nPos, strName);	
	DWORD_PTR dwData = m_ListView.GetItemData(nPos);
	m_ListView.DeleteString(nPos--);

	m_ListView.InsertString(nPos, strName);
	m_ListView.SetItemData(nPos, dwData);

	m_ListView.SetCurSel(nPos);
}

void DwgViewDlg::OnBnClickedButtonViewDown()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nPos = m_ListView.GetCurSel();
	if (nPos<0||nPos+1>=m_ListView.GetCount())		return;

	CString strName;
	m_ListView.GetText(nPos, strName);	
	DWORD_PTR dwData = m_ListView.GetItemData(nPos);
	m_ListView.DeleteString(nPos++);

	m_ListView.InsertString(nPos, strName);
	m_ListView.SetItemData(nPos, dwData);

	m_ListView.SetCurSel(nPos);
}

void DwgViewDlg::OnBnClickedButtonViewAdd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	EndDialog(IDC_BUTTON_VIEW_ADD);

	// 반복해서 뷰의 영역을 지정하는 함수...	
	MakeView();
}

void DwgViewDlg::OnBnClickedButtonViewDel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nPos = m_ListView.GetCurSel();
	if (nPos<0)		return;

	CString strViewName;
	m_ListView.GetText(nPos, strViewName);

	if(acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite)!=Acad::eOk)		return;
	AcDbDatabase* pDb = acdbHostApplicationServices()->workingDatabase();

	AcDbViewTable* pTbl;
	if(pDb->getViewTable(pTbl, AcDb::kForWrite)!=Acad::eOk)	return;

	AcDbViewTableRecord* pRec = NULL;
	if (pTbl->has(strViewName))
	{
		pTbl->getAt(strViewName, pRec, AcDb::kForWrite);
		pRec->erase();
		pRec->close();

		ViewItem* pItem = (ViewItem*)m_ListView.GetItemData(nPos);	
		if(pItem)	
			delete pItem;
		m_ListView.DeleteString(nPos);
	}
	pTbl->close();

	m_ListView.SetCurSel(nPos);

	acDocManager->unlockDocument(acDocManager->curDocument());
}


void DwgViewDlg::MakeView()
{
	if(acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite)!=Acad::eOk)		return;
	AcDbDatabase* pDb = acdbHostApplicationServices()->workingDatabase();

	ads_name ssname;
	while (ads_ssget(NULL, NULL, NULL, NULL, ssname)==RTNORM) 
	{
		long lCount;
		AcDbObjectIdArray idArray;
		ads_sslength(ssname, (Adesk::Int32*)&lCount);
		for (long i=0l; i<lCount;i++)
		{
			ads_name ename;
			if (ads_ssname(ssname, i, ename)==RTNORM) 
			{
				AcDbObjectId idEnt;
				if (acdbGetObjectId(idEnt, ename)==Acad::eOk)
					idArray.append(idEnt);		
			}
		}
		ads_ssfree(ssname);


		//static int nClr = 0;
		//nClr++;

		// extents
		double dLlX = 0, dLlY = 0, dUrX = 0, dUrY = 0;
		int nLen = idArray.length();
		for (int i=0;i<nLen;i++)
		{
			AcDbEntity* pEnt = NULL;
			if (acdbOpenObject(pEnt, idArray.at(i), AcDb::kForRead)==Acad::eOk)
			{
				AcDbExtents ext;
				pEnt->getGeomExtents(ext);

				if (i==0)
				{
					dLlX = ext.minPoint().x;
					dLlY = ext.minPoint().y;
					dUrX = ext.maxPoint().x;
					dUrY = ext.maxPoint().y;
				}
				else
				{
					if (dLlX > ext.minPoint().x)	dLlX = ext.minPoint().x;
					if (dLlY > ext.minPoint().y)	dLlY = ext.minPoint().y;
					if (dUrX < ext.maxPoint().x)	dUrX = ext.maxPoint().x;
					if (dUrY < ext.maxPoint().y)	dUrY = ext.maxPoint().y;
				}
				pEnt->close();
			}			
		}

		// 다음 가능 이름 찾기..
		AcDbViewTable* pTbl;
		pDb->getViewTable(pTbl, AcDb::kForWrite);

		AcDbViewTableIterator* pIter;
		pTbl->newIterator(pIter);

		int nLastCount=0;
		for (;!pIter->done();pIter->step())
		{
			AcDbViewTableRecord* pRec = NULL;
			if (pIter->getRecord(pRec, AcDb::kForRead)==Acad::eOk)
			{
				const TCHAR* pBuf = NULL;  // Unicode 2006.05	
				if (pRec->getName(pBuf)==Acad::eOk)	
				{
					CString strName(pBuf);
					if (strName.Find(STRING_POWER_PLOT_VIEW_TAG)!=-1)
					{
						int nTmp = _ttoi(strName.Right(3));  // Unicode 2006.05	
						if (nLastCount<nTmp)	nLastCount = nTmp;
					}
				}
				pRec->close();
			}
		}
		delete pIter;
		CString strViewName;
		strViewName.Format(_T("%s_%0.3d"), STRING_POWER_PLOT_VIEW_TAG, ++nLastCount);  // Unicode 2006.05	


		// 뷰 추가
		AcGePoint2d lf(dLlX, dLlY);
		AcGePoint2d ur(dUrX, dUrY);
		AcGeVector2d vec(ur-lf);

		AcDbViewTableRecord* pRec = NULL;
		pRec = new AcDbViewTableRecord;
		pRec->setName(strViewName);
		pRec->setCenterPoint(lf + vec/2);
		pRec->setWidth(vec.x);
		pRec->setHeight(vec.y);
		pTbl->add(pRec);
		pRec->close();

		pTbl->close();

		// grdraw...
		ads_point pt1, pt3;
		pt1[X] = dLlX; pt1[Y] = dLlY; pt1[Z] = 0.0; 
		pt3[X] = dUrX; pt3[Y] = dUrY; pt3[Z] = 0.0; 

		showRectang(pt1, pt3, 6, 1);
		showPoint(pt1, 6, 0);
		showPoint(pt3, 6, 0);
	}

	acDocManager->unlockDocument(acDocManager->curDocument());

}


// 뷰 만들기 부분.....?????
// 뷰... 
// 

// 뷰 지정. 버튼. 클릭시...
// ItemData.............


// 뷰 지정 버튼 클릭하면.. 
// 대화상자 감춤...  대화상자 표시..
// 확인. 또는 취소시?
// 모달이 아니라.. ShowWindow....


// 대화상자 생성하면 표시..종료하면... 삭제...
// 선택시 뷰 지정...
// 연속 뷰 만들기.....

// new 로 할당해.. ItemData 로 넣자...
// 로딩하면서..  좌표를 읽어서 할당. 아이템 리스트에.. 셋...
// 대화상자 종료시 해제.

// 모달로 하자.
// 좌표 지정...   객체 선택.. 좌표 지정...
// 줌을 범위보다...좀 더 크게...
// 리스트 지정점을.. 리스트에 저장.. 모달시 새로 로드.

// 새로 만들기. 연속....으로 하자......
// 선택된 이름과 좌표리스트 들이....표시됨..
// 이름. 좌하단. 우상단...  struct....
// 좌표.. 저장은...
// 

// 플롯 전용뷰.. 관리자...


