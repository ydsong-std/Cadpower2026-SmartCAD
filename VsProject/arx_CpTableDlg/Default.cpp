// Default.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <afxdllx.h>
#include "resource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "AcExtensionModule.h"
#include "tabledlg.h"
#include "acadentmake.h"

//#include "swlock.h"
//#include "isActiveCmd.h"

#include "ExcelTableDlg.h"

#ifndef GMRADIAN
#define GMRADIAN 0.017453288888889
#endif

void UserTableDraw(ads_point p, CTableDlg &CTD);
void SetTableDraw(ads_point p, CTableDlg &CTD);

//void CallTableDlg()
extern "C" void TableDraw()
{
	ads_printf(_T("\n>> TableDraw..."));

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}
 // When resource from this ARX app is needed, just
 // instantiate a local CTemporaryResourceOverride
	CAcModuleResourceOverride thisResource;

	CTableDlg _TableDlg(CWnd::FromHandle(adsw_acadMainWnd()));
	if (_TableDlg.DoModal()==IDOK) {
		///////////////////////////////////////////////////////
		ads_point p1, p2, p, lt, rb;
		int status;
		TCHAR prompt[80]; 
		double hx1, hy1, hx2, hy2, xmax, ymax;

		if (_TableDlg.m_insert_method==0) //공통 한점 받기.
			_stprintf(prompt, _T("\n시작점: ")); 
		else _stprintf(prompt, _T("\n영역의 대각선 시작점: ")); 
		status = GetPoint(NULL, prompt, p1);

		if (status==RTNONE)	{
			p1[X] = p1[Y] = p1[Z] = 0.0;
			status = RTNORM;
		}

		if (status!=RTNORM)	return;

		//ads_printf("<%lf, %lf>\n", p1[X], p1[Y]);
		
		if (_TableDlg.m_insert_method) { //입력방법이 두번째면 두번째 점을..
			status = GetCorner(p1, _T("영역의 대각선 끝점: "), p2); 
			switch (status) {
			case RTNORM :
				//ads_printf("<%lf, %lf>\n", p2[X], p2[Y]);
				break;
			default : return;
			}
		}
		////표가 그려질 시작 위치 구함//////////////////////////////////////
		switch (_TableDlg.m_insert_method) {
		case 0 : //사용자 입력 포인터 셋팅.
			ads_point_set(p1, p);
			p[X] += _TableDlg.m_insert_x;
			p[Y] += _TableDlg.m_insert_y;
			xmax = _TableDlg.m_row_array_sum;
			ymax = _TableDlg.m_column_array_sum;
			break;
		case 1 :
			//좌표계 좌하단이 기준인 경우..
			//대각선 두점을 좌상단에서 우하단의 형태로 정리.
			if (p1[X] < p2[X]) {
				lt[X] = p1[X];
				rb[X] = p2[X];
			} else {
				lt[X] = p2[X];
				rb[X] = p1[X];
			}
			if (p1[Y] > p2[Y]) {
				lt[Y] = p1[Y];
				rb[Y] = p2[Y];
			} else {
				lt[Y] = p2[Y];
				rb[Y] = p1[Y];
			}
			
			//표의 폭과 너비를 구한다//////////////////
			switch (_TableDlg.m_draw_base) {
			case 0 : //사용자 간격
				xmax = _TableDlg.m_row_array_sum; 
				ymax = _TableDlg.m_column_array_sum;
				break;
			case 1 : //일정 간격 및 갯수일 경우.
				//이 루틴을 거치면서 
				//_TableDlg의 m_row_count & m_row_width & m_column_count & m_column_height
				//값들이 셋팅이 된다. ==> Drawing시 간편
				if (_TableDlg.m_count_check && _TableDlg.m_space_check) { //둘다 참.
					xmax = _TableDlg.m_row_count * _TableDlg.m_row_width;
					ymax = _TableDlg.m_column_count * _TableDlg.m_column_height;
				} else if (_TableDlg.m_count_check) { //갯수..
					if (_TableDlg.m_row_count <= 0) return;
					if (_TableDlg.m_column_count <= 0) return;
					xmax = rb[X] - lt[X];
					ymax = lt[Y] - rb[Y];
					_TableDlg.m_row_width = xmax / _TableDlg.m_row_count;
					_TableDlg.m_column_height = ymax / _TableDlg.m_column_count;
				} else { //간격
					if (_TableDlg.m_column_height <= 0) return;
					if (_TableDlg.m_row_width <= 0) return;
					_TableDlg.m_row_count = (int)((rb[X] - lt[X]) / _TableDlg.m_row_width);
					_TableDlg.m_column_count = (int)((lt[Y] - rb[Y]) / _TableDlg.m_column_height);
					xmax = _TableDlg.m_row_count * _TableDlg.m_row_width;
					ymax = _TableDlg.m_column_count * _TableDlg.m_column_height;
				}
				break;
			}
			//////////////////////////////////////////

			hx1 =  xmax/ 2;
			hy1 =  ymax/ 2;
						
			hx2 = (rb[X] - lt[X]) / 2;
			hy2 = (lt[Y] - rb[Y]) / 2;
			//정렬 방법에 따른 위치 셋팅..
			switch (_TableDlg.m_draw_align) {
			case 0 : //왼쪽
				p[X] = lt[X]; break;
			case 1 : //가운데
				p[X] = (rb[X] - hx2) - hx1; break;
			case 2 : //오른쪽
				p[X] = rb[X] - xmax; break;
			}
			switch (_TableDlg.m_draw_align2) {
			case 0 : //위
				p[Y] = lt[Y]; break;
			case 1 : //중간
				p[Y] = (lt[Y] - hy2) + hy1; break;
			case 2 : //아래
				p[Y] = rb[Y] + ymax; break;
			}
			break;
			////////////////////////////////////
		}
		/////////////////////////////////////////////////////////////////////
		switch (_TableDlg.m_draw_base) {
		case 0 : //사용자 간격..
			UserTableDraw(p, _TableDlg);
			break;
		case 1 : //지정한 갯수와 일정한 간격.
			SetTableDraw(p, _TableDlg);
			break;
		}
	}
}

void UserTableDraw(ads_point p, CTableDlg &CTD)
{
	double xmax = CTD.m_row_array_sum;
	double ymax = CTD.m_column_array_sum;
	struct _NumBuf *NB=NULL;
	double data=-1;
	double innerwidth = 0.0, outerwidth = 0.0;
	int count, i;
	ads_point spt, ept, tpt;
	POSITION pos;
	CList<_NumBuf*, _NumBuf*> DL;

	//Set Line Width
	if (CTD.m_inner_line_width_check)
		innerwidth = CTD.m_inner_line_width;
	if (CTD.m_outer_line_width_check)
		outerwidth = CTD.m_outer_line_width;
	//TableOuterLine
	ads_point_set(p, spt);
	ads_polar(p, 0, xmax, tpt);
	ads_polar(tpt, 270*GMRADIAN, ymax, ept);
	if (!MakePolyRect(spt, ept, outerwidth)) return;
	//Draw Row Line
	pos = CTD.m_row_list.GetTailPosition();
	ads_point_set(p, tpt);
	count = 1;
	while (pos) {
		NB = CTD.m_row_list.GetPrev(pos);
		if (!NB->type) {
			data = NB->data;
			ads_polar(tpt, 0, data, spt);
			ads_polar(spt, 270*GMRADIAN, ymax, ept);
			if (pos && !MakePolyLine(spt, ept, innerwidth)) return;
			ads_point_set(spt, tpt);
		} else {
			if (pos) NB = CTD.m_row_list.GetPrev(pos);
			else return;
			count = (int)NB->data;
			for (i=0; i<count-1; i++) {
				ads_polar(tpt, 0, data, spt);
				ads_polar(spt, 270*GMRADIAN, ymax, ept);
				if (i<count-2 && !MakePolyLine(spt, ept, innerwidth)) return;
				else if (pos && !MakePolyLine(spt, ept, innerwidth)) return;
				ads_point_set(spt, tpt);
			}
		}
	}
	//Draw Column Line
	pos = CTD.m_column_list.GetTailPosition();
	ads_point_set(p, tpt);
	count = 1;
	while (pos) {
		NB = CTD.m_column_list.GetPrev(pos);
		if (!NB->type) {
			data = NB->data;
			ads_polar(tpt, 270*GMRADIAN, data, spt);
			ads_polar(spt, 0, xmax, ept);
			if (pos && !MakePolyLine(spt, ept, innerwidth)) return;
			ads_point_set(spt, tpt);
		} else {
			if (pos) NB = CTD.m_column_list.GetPrev(pos);
			else return;
			count = (int)NB->data;
			for (i=0; i<count-1; i++) {
				ads_polar(tpt, 270*GMRADIAN, data, spt);
				ads_polar(spt, 0, xmax, ept);
				if (i<count-2 && !MakePolyLine(spt, ept, innerwidth)) return;
				else if (pos && !MakePolyLine(spt, ept, innerwidth)) return;
				ads_point_set(spt, tpt);
			}
			count = 1; //에러 산술식인 경우 오동작을 막기 위해 재초기화
		}
	}
}

void SetTableDraw(ads_point p, CTableDlg &CTD)
{
	double xmax = CTD.m_row_count * CTD.m_row_width;
	double ymax = CTD.m_column_count * CTD.m_column_height;
	int i;
	ads_point spt, ept, tpt;
	double innerwidth=0.0, outerwidth=0.0;

	//Set Line Width
	if (CTD.m_inner_line_width_check)
		innerwidth = CTD.m_inner_line_width;
	if (CTD.m_outer_line_width_check)
		outerwidth = CTD.m_outer_line_width;
	//Table Outer Line
	ads_point_set(p, spt);
	ads_polar(p, 0, xmax, tpt);
	ads_polar(tpt, 270*GMRADIAN, ymax, ept);
	if (!MakePolyRect(spt, ept, outerwidth)) return;
	//Draw Row Line
	ads_point_set(p, tpt);
	for (i=0; i<CTD.m_row_count-1; i++) {
		ads_polar(tpt, 0, CTD.m_row_width, spt);
		ads_polar(spt, 270*GMRADIAN, ymax, ept);
		if(!MakePolyLine(spt, ept, innerwidth)) return;
		ads_point_set(spt, tpt);
	}
	//Draw Column Line
	ads_point_set(p, tpt);
	for (i=0; i<CTD.m_column_count-1; i++) {
		ads_polar(tpt, 270*GMRADIAN, CTD.m_column_height, spt);
		ads_polar(spt, 0, xmax, ept);
		if(!MakePolyLine(spt, ept, innerwidth)) return;
		ads_point_set(spt, tpt);
	}
}

/////////////////////////////////////////////////////////////////////////////
//	added by lado

int GetCurrentExcelVersion();

extern "C" void Excel2Table()
{
	ads_printf(_T("\nExcel로 표 그리기..")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	int nVersion = GetCurrentExcelVersion();
	switch (nVersion) {
	case -1:
		AfxMessageBox(_T("System 내에 설치된 Excel을 찾을 수 없습니다.")); 
		return;
//	case 8 :
	case 9 :
	case 10:
	case 11:	//-- by iknow... 2004.01.16 --// Excel 2003 버전 추가.
		break;
//	default:
//		AfxMessageBox("지원되지 않는 Excel version입니다.");
		return;
	}

	if (!AfxOleInit()) {
        AfxMessageBox(_T("초기화 실패..")); 
        return;
    }

	double dScale = 1.0;
	{
		struct resbuf rb;
		ads_getvar(_T("LTSCALE"), &rb); 
		dScale = rb.resval.rreal;
	}

	CAcModuleResourceOverride thisResource;

	ladoTable table;
	CExcelTableDlg dlg;
	dlg.SetExcelVersion(nVersion);
	dlg.SetTable(&table);
	dlg.m_dTextHeight = dScale;

	if (dlg.DoModal() == IDOK) {
		//double dHMargin = dlg.m_dHMargin;
		double dHMargin = dlg.m_dHMargin*dlg.m_dTextHeight;
		//double dVMargin = dlg.m_dVMargin;
		double dVMargin = dlg.m_dVMargin*dlg.m_dTextHeight;
		int nDLineIndex;
		if (dlg.m_bDrawTitle) nDLineIndex = dlg.m_nTitleRow-1;
		else nDLineIndex = -1;

		DrawTable(table, dHMargin, dVMargin, nDLineIndex,
				dlg.m_cbLayer.GetName(), dlg.m_nLineColor);
	}
}

int GetCurrentExcelVersion()
{
	HRESULT hr = S_OK;
	CLSID clsID;
	LPOLESTR buf;

	hr = ::CLSIDFromProgID(L"Excel.Application", &clsID);
	if (FAILED(hr)) return -1;
	hr = ::ProgIDFromCLSID(clsID, &buf);
	if (FAILED(hr)) return -1;
	CString strVersion = buf;
	//::SysFreeString(buf);
	::CoTaskMemFree(buf);
//	AfxMessageBox(strVersion);
	int nVersion = _ttoi(strVersion.Mid(strVersion.ReverseFind(_T('.'))+1)); 

	return nVersion;
}

extern "C" void PurgeText()
{
	ads_printf(_T("\n빈 문자 객체 삭제하기..")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForRead);
	pTable->close();
	if (es != Acad::eOk) return;

	AcDbBlockTableRecordIterator* pIter;
	es = pRecord->newIterator(pIter);
	if (es != Acad::eOk) { pRecord->close(); return; }

	int nCount = 0;
	AcDbEntity* pEntity;
	for (; !pIter->done(); pIter->step()) {
		es = pIter->getEntity(pEntity, AcDb::kForRead);
		if (es != Acad::eOk) continue;

		if (pEntity->isKindOf(AcDbText::desc())) {
			TCHAR* buf = AcDbText::cast(pEntity)->textString(); 
			if (_tcslen(buf)<1) { 
				pEntity->upgradeOpen();
				pEntity->erase();
				nCount++;
			}
			free(buf);
		}
		else if (pEntity->isKindOf(AcDbMText::desc())) {
			TCHAR* buf = AcDbMText::cast(pEntity)->contents(); 
			if (_tcslen(buf)<1) { 
				pEntity->upgradeOpen();
				pEntity->erase();
				nCount++;
			}
			free(buf);
		}

		pEntity->close();
	}

	pRecord->close();

	ads_printf(_T("\n>> %d개의 빈 문자 객체 삭제됨 !!"), nCount); 
}
