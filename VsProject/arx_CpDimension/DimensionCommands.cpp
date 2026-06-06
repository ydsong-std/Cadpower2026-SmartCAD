//
// ObjectARX defined commands

#include "StdAfx.h"




	
extern CDimMainDlg _DimMainDlg;
void _DimCommand(int index, bool direct = false);	//-- by iknow... 2003.06.23 --//
ads_name m_dimSet;



//-----------------------------------------------------------------------------
void add2DimSet4Explode(AcDbObjectId& objId)
{
	ads_name ent;
	objIdToEname(objId, ent);
	ads_ssadd(ent, m_dimSet, m_dimSet);  // 생성된 치수 추가..
	ads_name_clear(ent);
}
//-----------------------------------------------------------------------------
void setDimensionVarEntLast()
{
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#ifdef	_R14_	//-- by iknow... 2003.06.23 --//
	ads_command(RTSTR, PAUSE, RTNONE);  // ads_command 로 하는 생성보다 선행하지 않는 트릭 ???
#endif

	ads_name lastDim;
	ads_entlast(lastDim);
	AcDbObjectId idLastDim, idDimstyle;
	acdbGetObjectId(idLastDim, lastDim);	

	double dTmp = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
	setDimensionVar(idLastDim, _DimMainDlg.GetSelDimstyleId(), dTmp);
}

//-----------------------------------------------------------------------------

void DimDlg()
{
	ads_printf(_T("\n>> 치수 그리기..."));	

	CTemporaryResourceOverride thisResource;
	if (_DimMainDlg.DoModal()!=IDOK)		return;
	if (_DimMainDlg.m_nSelTab==0) {
		switch (_DimMainDlg.m_nMethod) {
		case 0 : // Point Dim Draw
			if (_DimMainDlg.m_nOptHVA == 0)		_DimCommand(2);
			else if (_DimMainDlg.m_nOptHVA==1)	_DimCommand(3);
			else								_DimCommand(4);
			break;
		case 1 : //Window Dim Draw
			if (_DimMainDlg.m_nOptHVA==0)		_DimCommand(6);
			else if (_DimMainDlg.m_nOptHVA==1)	_DimCommand(7);
			else								_DimCommand(8);
			break;
		case 2 : //Sub Dim Draw
			if (_DimMainDlg.m_nOptUpDn==0)		_DimCommand(10);
			else								_DimCommand(11);
			break;
		case 3 : //Line Dim Draw
			if (_DimMainDlg.m_nOptMaAt==0)		_DimCommand(13);
			else								_DimCommand(14);
			break;
		case 4 : //Entity Dim Draw
			if (_DimMainDlg.m_nOptHVA==0)		_DimCommand(16);
			else if (_DimMainDlg.m_nOptHVA==1)	_DimCommand(17);
			else								_DimCommand(18);
			break;
		case 5 :	_DimCommand(19);	break;
		case 6 :	_DimCommand(20);	break;
		case 7 :	_DimCommand(21);	break;
		}
	}
	else {		
		switch (_DimMainDlg.m_nMethod)	{
		case 0 :	_DimCommand(31);	break;
		case 1 :	_DimCommand(32);	break;
		case 2 :	_DimCommand(33);	break;
		case 3 :	_DimCommand(34);	break;
		case 4 :	_DimCommand(35);	break;
		case 5 :	_DimCommand(36);	break;
		case 6 :	_DimCommand(37);	break;
		case 7 :	_DimCommand(38);	break;
		}		
	}
}

void DimSetup()				{	DimDlg();				}
void DimPointDraw()			{	_DimCommand(1, true);	} // 1. 그리기.
void DimPointDrawH()		{	_DimCommand(2, true);	}
void DimPointDrawV()		{	_DimCommand(3, true);	}
void DimPointDrawA()		{	_DimCommand(4, true);	}

void DimWindowDraw()		{	_DimCommand(5, true);	}
void DimWindowDrawH()		{	_DimCommand(6, true);	}
void DimWindowDrawV()		{	_DimCommand(7, true);	}
void DimWindowDrawA()		{	_DimCommand(8, true);	}

void DimSubDraw()			{	_DimCommand(9, true);	}
void DimSubDrawUp()			{	_DimCommand(10, true);	}
void DimSubDrawDn()			{	_DimCommand(11, true);	}

void DimLineDraw()			{	_DimCommand(12, true);	}
void DimLineDrawManu()		{	_DimCommand(13, true);	}
void DimLineDrawAuto()		{	_DimCommand(14, true);	}

void DimEntityDraw()		{	_DimCommand(15, true);	}
void DimEntityDrawH()		{	_DimCommand(16, true);	}
void DimEntityDrawV()		{	_DimCommand(17, true);	}
void DimEntityDrawA()		{	_DimCommand(18, true);	}
void DimRadiusDraw()		{	_DimCommand(19, true);	}
void DimAngularDraw()		{	_DimCommand(20, true);	}
void DimArcDraw()			{	_DimCommand(21, true);	}

void DimBlockChange()		{	_DimCommand(31, true);	} //2. 수정하기.
void DimDivide()			{	_DimCommand(32, true);	}
void DimUnion()				{	_DimCommand(33, true);	}
void DimTextChange()		{	_DimCommand(34, true);	}
void DimTextMove()			{	_DimCommand(35, true);	}
void DimHome()				{	_DimCommand(36, true);	}
void DimReset()				{	_DimCommand(37, true);	}
void DimReset2()			{	_DimCommand(38, true);	}

//-- by iknow... 2003.06.23 --//
void _DimCommand(int index, bool direct)	// 바로 실행 되는 경우를 별도 처리.
{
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

	if (direct) 
	{
		_DimMainDlg.m_dCpScale = getCpScale();
		_DimMainDlg.LoadProfile();		//-- by iknow... 2003.06.23 --//
		_DimMainDlg.LoadDimstyleData();	// 치수 그리기 기본값 적재. 이전 or 기본값.
	}
//	UpdateDimension();		//-- by iknow... 2003.06.27 --// 왜 했더라?
	int osmode;
	VarSetShort(_T("CMDECHO"), 0);	//	환경 저장.	
	VarGetShort(_T("OSMODE"), osmode);	

	AcDbObjectId oldlayerid;
	oldlayerid = acdbCurDwg()->clayer();
//	oldlayerid = getcurrentlayer();

	TCHAR strbuf[50];	
	Check_Layer(_T("C21"), strbuf);	
	CString LAYER = strbuf;
//	CString LAYER = _getLayerName("C21");
//	_makeCurLayer(LAYER);
	setLayer(LAYER);

//-- by iknow... 2003.05.15 --//	치수 환경변수  대화상자 설정값으로 대체
//	int dimse1, dimse2;
//	double dimscale, dimdli;
//	VarGetShort("DIMSE1", dimse1);
//	VarGetShort("DIMSE2", dimse2);
//	VarGetReal("DIMSCALE",  dimscale);
//	VarGetReal("DIMDLI",  dimdli);

//-- by iknow... 2003.06.30 --//
	int ortho;
	VarGetShort(_T("ORTHOMODE"), ortho);	
//	VarGetShort("SNAPANG", snapang);

	ads_name_clear(m_dimSet);			// 명령이 끝난후 모인 치수들을 분해.
	ads_ssadd(NULL, NULL, m_dimSet);	// Makedimension 에서 만들어진 각각의 치수를 추가.

	switch (index) {
	case 1	:	PD();			break;
	case 2	:	_pdVar(_T("H\0"));	break;	
	case 3	:	_pdVar(_T("V\0"));	break;	
	case 4	:	_pdVar(_T("A\0"));	break;	

	case 5	:	WD();			break;
	case 6	:	_wdVar(_T("H\0"));	break;	
	case 7	:	_wdVar(_T("V\0"));	break;	
	case 8	:	_wdVar(_T("A\0"));	break;	

	case 9	:	SD();			break;
	case 10 :	SD_Up();		break;
	case 11	:	SD_Dn();		break;

	case 12 :	LD();			break;
	case 13 :	LD_Manual();	break;
	case 14 :	LD_Auto();		break;

	case 15 :	ED();			break;
	case 16 :	_edVar(_T("H\0"));	break;	
	case 17 :	_edVar(_T("V\0"));	break;	
	case 18 :	_edVar(_T("A\0"));	break;	

//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_		//-- by iknow... 2003.06.27 --//
//				R14에서는 dimangular...  lookupGlobalCmd 사용불가.
//				R15에서는 ads_command로 dimangular... 실행난해.(PAUSE,by Entity, by Explode...)
	case 19 :
				VarSetShort(_T("CMDECHO"), 1);	//-- by iknow... 2003.06.27 --// 프롬프트 안보여서 추가.	
				ads_command(RTSTR, _T("dimradius"), RTSTR, PAUSE, RTNONE);	
				setDimensionVarEntLast();
				VarSetShort(_T("CMDECHO"), 0);	
				break;
	case 20 :	
				VarSetShort(_T("CMDECHO"), 1);	
				ads_command(RTSTR, _T("dimangular"), RTSTR, PAUSE, RTNONE);	
				setDimensionVarEntLast();
				VarSetShort(_T("CMDECHO"), 0);	
				break;
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_	
	case 19 :	runByFunctionAddr(_T("dimradius"));	
				setDimensionVarEntLast();
				break;
	case 20 :	runByFunctionAddr(_T("dimangular"));	
				setDimensionVarEntLast();
				break;
#endif
	case 21 :	DimArcDrawFunc();		break;

	case 31 :	DimBlkChangeFunc();		break;   //DimBlockChange  
	case 32 :	DimDivideFunc();		break;   //DimDivide 
	case 33 :	DimUnionFunc();			break;   //DimUnion  

	case 34 :	DimTextChangeFunc();	break;   //DimTextChange  
	case 35 :	DimTextMoveFunc();		break;   //DimTextMove  

	case 36 :	DimTextHomeFunc();		break;   //DimHome  
	case 37 :	DimEntityResetFunc();	break;   //DimReset
	case 38 :	DimEntityReset2Func();	break;   
	}

	if (_DimMainDlg.m_bExplode) {	// 내부루틴생성치수 explode 처리....
		long len = 0L;
		ads_sslength(m_dimSet, (Adesk::Int32*)&len);
		for(int i=0L; i<len; i++)	{
			ads_name tmp;
			ads_ssname(m_dimSet,i,tmp);
			ads_command(RTSTR, _T("explode"), RTENAME, tmp, RTNONE);	
			ads_name_clear(tmp);
		}
		ads_name_clear(m_dimSet);
	}

//-- by iknow... 2003.05.15 --//
	acdbCurDwg()->setClayer(oldlayerid);
//	setlayer(oldlayerid);

	VarSetShort(_T("CMDECHO"), 1);	
	VarSetShort(_T("OSMODE"), osmode);	
//-- by iknow... 2003.05.15 --//	치수 환경변수  대화상자 설정값으로 대체
//	VarSetShort("DIMSE1", dimse1);
//	VarSetShort("DIMSE2", dimse2);
//	VarSetReal("DIMSCALE",  dimscale);
//	VarSetReal("DIMDLI",  dimdli);

//-- by iknow... 2003.06.30 --//
	VarSetShort(_T("ORTHOMODE"), ortho);	
//	VarSetShort("SNAPANG", snapang);

}
//-----------------------------------------------------------------------------
/*	// blocked by iknow...... replace with DimDlg
// This is command 'CPDIMDLG'
void DimDlg(int SelTab)
{
	// TODO: Implement the command
	if (!LOCK_OK()) {
		ads_printf("\n<*ERROR*> 캐드파워 권한 정보가 없습니다.");
		return;
	}
	CString DwgName;
 // When resource from this ARX app is needed, just
 // instantiate a local CTemporaryResourceOverride
	CTemporaryResourceOverride thisResource;
	AcDbObjectId oldlayerid;
	int osmode, ortho;

	oldlayerid = getcurrentlayer(); //현재 레이어 기억....
	VarGetShort("OSMODE", osmode);
	VarGetShort("ORTHOMODE", ortho);
	CString LAYER = _getLayerName("C21");
	//AcadCmdView(FALSE);
	VarCmdEcho(0); // 위 줄 대체 - by lado
	_makeCurLayer(LAYER);

	_DimMainDlg.m_nSelTab = SelTab;

	if (_DimMainDlg.DoModal() == IDOK) {
		//struct resbuf dli;
		//ads_getvar("DIMDLI",  &dli);

	//	dimInitialize();

		if (_DimMainDlg.m_nSelTab == 0) { //Drawing
			switch (_DimMainDlg.m_nMethod) {
			case 0 : //Point Dim Draw
				ads_printf("Point Dim Draw");
			//	PD(); 
				break;
			case 1 : //Window Dim Draw
				ads_printf("Window Dim Draw");
			//	WD(); 
				break;
			case 2 : //Sub Dim Draw
				ads_printf("Sub Dim Draw");
			//	SD();
				break;
			case 3 : //Line Dim Draw
				ads_printf("Line Dim Draw");
			//	LD();
				break;
			case 4 : //Entity Dim Draw
				ads_printf(_T("Entity Dim Draw"));	
			//	ED();
				break;
			case 5 : //Radius Dim Draw
				VarSetShort(_T("SNAPANG"), 0);	
				ads_printf(_T("\n>> Radius Dimmension Draw..."));	
				ads_command(RTSTR, _T("_dimradius"), RTNONE);	
				//AcadCmdView(TRUE);
				VarCmdEcho(1); // 위 줄 대체 - by lado
				break;
			case 6 : //Angular Dim Draw
				VarSetShort(_T("SNAPANG"), 0);	
				ads_printf(_T("\n>> Angular Dimmension Draw..."));	
				ads_command(RTSTR, _T("_dimangular"), RTNONE);	
				//AcadCmdView(TRUE);
				VarCmdEcho(1); // 위 줄 대체 - by lado
				//AD();
				break;
			}
		} else { //Modify
			switch (_DimMainDlg.m_nMethod) {
			case 0 : //Dim Dot Block change
				ads_printf(_T("\n>> Dimension Block Change..."));	
			//	DimBlkChange();
				break;
			case 1 : //Dim Divide
				ads_printf(_T("Dim Divide"));	
			//	DimDivide();
				break;
			case 2 : //Dim Union
				ads_printf(_T("Dim Union"));	
			//	DimUnion();
				break;
			case 3 : //Dim Text Modify
				ads_printf(_T("Dim Text Modify"));	
			//	DimTextModify();
				break;
			case 4 : //Dim Text Move
				ads_printf(_T("Dim Text Move"));	
			//	DimTextMove();
				break;
			case 5 : //Dim Config Reset all or some dim entity.
				ads_printf(_T("Dim Config Reset"));	
			//	DimEntityReset();
				break;
			case 6 : //Dim Text Home
				ads_printf(_T("Dim Text Home"));	
			//	DimTextHome();
				break;
			}
		}		
		//ads_setvar("DIMDLI", &dli);
		VarSetShort(_T("SNAPANG"), 0);	
		ads_retvoid();
	}
	//AcadCmdView(TRUE);
	VarCmdEcho(1); // 위 줄 대체 - by lado
	setlayer(oldlayerid); //이전 레이어 복원...
	VarSetShort(_T("OSMODE"), osmode);	
	VarSetShort(_T("ORTHOMODE"), ortho);	
}
*/







