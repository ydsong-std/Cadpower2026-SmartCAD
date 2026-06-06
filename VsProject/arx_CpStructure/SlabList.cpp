// SlabList.cpp: implementation of the CSlabList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include "SlabList.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "profilefunc.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSlabList::CSlabList()
{

}

CSlabList::~CSlabList()
{

}

bool CSlabList::CalcRatio(double width, double height)
{
	return ( width < 25.0*height/m_nCount );
}

void CSlabList::WatchType(CString temp)
{
	if (temp.IsEmpty()) return;

	int i;
	for (i=0; i<m_Type.GetSize(); i++) 
		if (temp == m_Type[i] || temp<_T("A") || temp>_T("L")) break; 
	if (i==m_Type.GetSize()) 
		m_Type.Add(temp); 
}

void CSlabList::Draw(ads_point fp, ads_point lp)
{
	TCHAR section[16] = _T("SLAB LIST");  
	int count;
	_LoadPro(section, _T("COUNT"), count, 0, m_strINIFile);  
	DrawFrame(count, fp, lp);

	TCHAR title[30];  
	//CString data;
	TCHAR data[256];  

	for (int i=0; i<count; i++) {
		_stprintf(title, _T("DATA%d"), i);  
		_LoadPro(section, title, data, _T(""), m_strINIFile);
		//if (!data.IsEmpty()) {
		if (_tcslen(data)>0) {  
			Parse(data);
			DrawRecord(fp, lp, i);
		}
	}

	DrawSection(fp, lp, count);
}

void CSlabList::DrawFrame(int count, ads_point fp, ads_point lp)
{
	// OutLine 그리기
	DrawBox(fp, lp, 5);

	sell_h = (fp[Y] - lp[Y])/(count + 1.0); // sell unit 높이
	sell_w = (lp[X] - fp[X])/25.0; // sell unit 폭
	
	// 가로선 긋기
	ads_point pt = {fp[X], fp[Y] - sell_h, fp[Z]};
	ArrayLine(pt, 1, lp[X] - fp[X], count, sell_h);

	// 세로선 긋고 index까지 넣기
	AcGePoint3d colPt[2], txtPt;
	AcDbLine *pColline[15];
	//char index[13][8] = {"Name", "typ", "thk", "Short1", "Short2", "Short3", "Short4", "Short5", "Long-A", "Long-B", "Long-C", "Long-D", "Long-E"};
	TCHAR index[13][8] = {_T("부재"), _T("종류"), _T("두께"), _T("배근1"), _T("배근2"), _T("배근3"), _T("배근4"), _T("배근5"), _T("배근A"), _T("배근B"), _T("배근C"), _T("배근D"), _T("배근E")};  

	txtPt.y = fp[Y] - 0.5*sell_h;
	txtPt.x = fp[X] + 1.5*sell_w;
	DrawText(txtPt, index[0], 0.3*sell_h, 2);

	colPt[0].y = fp[Y];
	colPt[1].y = lp[Y];
	colPt[0].x = colPt[1].x = fp[X] + 3.0*sell_w;
	pColline[0] = new AcDbLine(colPt[0], colPt[1]);
	PostToDb(pColline[0], 5);
//	pColline[0]->close();

	for (int i=1; i<12; i++) {
		if (i<3) {
			pColline[i] = OffsetLine(pColline[i-1], 1, 0, sell_w);
			txtPt.x = pColline[i]->startPoint().x - 0.5*sell_w;
		}
		else {
			pColline[i] = OffsetLine(pColline[i-1], 1, 0, 2.0*sell_w);
			txtPt.x = pColline[i]->startPoint().x - sell_w;
		}
		PostToDb(pColline[i], 5);
		DrawText(txtPt, index[i], 0.3*sell_h, 2);
		pColline[i-1]->close();

		if (i==11) {
			txtPt.x = pColline[i]->startPoint().x + sell_w;
			DrawText(txtPt, index[i+1], 0.3*sell_h, 2);
			pColline[i]->close();
		}
	}
}

void CSlabList::DrawRecord(ads_point fp, ads_point lp, int cnt)
{
	AcGePoint3d txtPt;
	txtPt.x = fp[X];
	txtPt.y = fp[Y] - (1.5 + cnt)*sell_h;
	
	for (int i=0; i<13; i++) {
		if (i==0) txtPt.x += 1.5*sell_w;
		else if (i==1) txtPt.x += 2.0*sell_w;
		else if (i==2) txtPt.x += sell_w;
		else if (i==3) txtPt.x += 1.5*sell_w;
		else txtPt.x += 2.0*sell_w;

		DrawText(txtPt, m_Item[i], 0.3*sell_h);
	}
}

void CSlabList::DrawSection(ads_point fp, ads_point lp, int count)
{
	m_Type.FreeExtra();

	AcGePoint3d colPt[2],txtPt;
	ads_point ip;
	ads_real scale = (fp[Y] - lp[Y])/200.0;
	TCHAR buf[20];  
	//colPt[0].y = fp[Y] - 11.0*sell_h;
	//colPt[1].y = fp[Y];
	//colPt[0].x = colPt[1].x = fp[X];
	txtPt.y = fp[Y] - (6.5 + count)*sell_h;
	ip[Y] = fp[Y] - (4.0 + count)*sell_h;
	ip[Z] = 0.0;
	int quot = m_Type.GetSize()/4;

	for (int j=0; j<quot+1; j++) {
		for (int i=1; i<4; i++) {
		//	colPt[0].x = colPt[1].x = colPt[1].x + 25.0*sell_w/nType;
		//	AcDbLine *pCenline = new AcDbLine(colPt[1], colPt[0]);
		//	PostToDb(pCenline);
		//	pCenline->close();
			txtPt.x = ip[X] = fp[X] + 25.0*(i - 0.5)*sell_w/4;
			_tcscpy(buf, InsertSection(ip, scale));  
			if (_tcscmp(buf, _T("FAULT"))==0) break;  
			DrawText(txtPt, buf, 0.3*sell_h);

			if (i==3) {
				txtPt.x = ip[X] = ip[X] + 25.0*sell_w/4;
				_tcscpy(buf, InsertSection(ip, scale));  
				if (_tcscmp(buf, _T("FAULT"))==0) break;  
				DrawText(txtPt, buf, 0.3*sell_h);
			}
		}
		ip[Y] -= 6.0*sell_h;
		txtPt.y -= 6.0*sell_h;
	}
}

CString CSlabList::InsertSection(ads_point ip, ads_real scale)
{
	CString path = m_strDwgPath + _T("\\");  

	int nType = m_Type.GetSize();
	int i;
	for(i=0; i<nType; i++) if(m_Type[i] == _T("A")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_A.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류A");}//"TYPE-A";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("B")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_B.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류B");}//"TYPE-B";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("C")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_C.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류C");}//"TYPE-C";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("D")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR,path+_T("SLAB_D.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류D");}//"TYPE-D";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("E")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_E.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류E");}//"TYPE-E";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("F")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_F.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류F");}//"TYPE-F";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("G")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_G.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류G");}//"TYPE-G";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("H")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_H.DWG"),
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류H");}//"TYPE-H";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("I")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_I.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류I");}//"TYPE-I";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("J")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_J.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류J");}//"TYPE-J";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("K")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_K.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류K");}//"TYPE-K";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("L")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("SLAB_L.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류L");}//"TYPE-L";}  
	return _T("FAULT");  
}
