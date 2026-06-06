
#include "stdafx.h"
#include "stdarx.h"
#include "afxtempl.h"
#include "BlockFunc.h"
#include "LibFunc.h"

/*------------------------------------------------------------------------------*/
//범례표 그리기
double GetTextWidth(CString text, double TextHeight, CString style);
void MakeSymbolList(CString WorkPath, CStringList& SymbolList);
void LoadSymbolInfo(CString WorkPath, CString SymbolName, CString& HanName, CString& EngName, CString& Comment);
AcDbObjectId MakeText(ads_point bpt, CString text, CString style, 
					  int Align, double height, char LN[256], int LC,
					  double cellHeight, double cellWidth);
AcDbObjectId MakeLine(ads_point spt, double dist, int mode); //mode 1:Hor 0:Ver
AcDbObjectId InsertSymbolInCell(CString Name, ads_point lbt, double width, double height);
struct SymbolInfo {
	CString Name;
	int count;
	CString HanName, EngName, Comment;
	double nWidth, hWidth, eWidth, cWidth;
};

typedef CList<SymbolInfo*, SymbolInfo*> SYMBOLINFO;
//1 심볼 갯수 확인.. 표현할 심볼이 없으면 그냥 리턴
//2 심볼을 일정한 크기로 스케일.
//3 해당 내용들을 기입하고 objectId를 획득해놓음.
//4 가로 길이 판정해서 가장 큰것들로만 이루어진 표를 생성
//5 해당 표에 해당 내용을 위치 시킴.
void DrawLightSymbolLegend(int& Language, BOOL& Comment, 
		char TextStyle[256], char TextLayer[256], double& TextHeight, int& TextColor,
		char TitleStyle[256], char TitleLayer[256], double& TitleHeight, int& TitleColor,
		char WorkPath[_MAX_PATH])
{
	CStringList SymbolList;
	MakeSymbolList(WorkPath, SymbolList);
	if (!SymbolList.GetCount()) {
		ads_printf("\n<*WARNING*> Not exist Symbol files..");
		return; //심볼이 하나도 없다면....
	}

	//Get Block List 
	struct resbuf *filter;
	ads_name ssname, ename;

	filter = ads_buildlist(RTDXF0, "INSERT", NULL);
	if (!filter) {
		ads_fail("\n<*ERROR*> Create to filter.\n");
		return;
	}
	ads_ssget("X", NULL, NULL, filter, ssname);
	ads_relrb(filter);
	long count=0;
	if (ads_sslength(ssname, &count)!=RTNORM) {
		ads_printf("\n<* !!! *> 삽입된 심볼이 하나도 없습니다.");
		return;
	}
	//가져온 도면상의 블럭중에 심볼 목록에 있는 것들만 추린다.
	SYMBOLINFO SC; //도면상에 삽입된 심볼의 이름&수&정보
	AcDbObjectId objId;
	AcDbBlockReference *pBlock=NULL;
	AcDbBlockTableRecord *pRecord=NULL;
	POSITION POS;
	SymbolInfo *SI=NULL;
	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);
		acdbGetObjectId(objId, ename);
		if (isExistXdata(objId, _T("XDATA"), _T("LIGHT"))) continue; //비고란 심볼
		if (acdbOpenObject(pBlock, objId, AcDb::kForRead) != Acad::eOk) {
			ads_ssfree(ssname);
			return;
		}
		objId = pBlock->blockTableRecord();
		pBlock->close();
		if (acdbOpenObject(pRecord, objId, AcDb::kForRead) != Acad::eOk) {
			ads_ssfree(ssname);
			return;
		}
		char *name=NULL;
		pRecord->getName(name);
		pRecord->close();
		POS = SC.GetHeadPosition();
		BOOL FIND=FALSE;
		while (POS) { //심볼 정보에 있는지부터 검색
			SymbolInfo *SI = SC.GetNext(POS);
			if (!SI->Name.CompareNoCase(name)) {
				SI->count++;
				FIND=TRUE;
				break;
			}
		}
		if (!FIND && SymbolList.Find(name)) { //심볼 정보에 안들어가 있다면...
			SI = new SymbolInfo;
			SI->Name.Format("%s", name);
			SI->count = 1;
			LoadSymbolInfo(WorkPath, SI->Name, SI->HanName, SI->EngName, SI->Comment);
			SC.AddTail(SI);
		}
		delete name;
	}
	ads_ssfree(ssname);
	if (!SC.GetCount()) {
		ads_printf("\n<* !!! *> 삽입된 심볼이 하나도 없습니다.");
		return;
	}

	CString sTitle, sSymbol, sName, sCount, sComment;
	if (Language==0) { //한글
		sTitle = _T("범례");
		sSymbol = _T("부호");
		sName = _T("명칭");
		sCount = _T("수량");
		sComment = _T("비고");
	} else { //영문
		sTitle = _T("LEGEND");
		sSymbol = _T("SYMBOL");
		sName = _T("NAME");
		sCount = _T("COUNT");
		sComment = _T("COMMENT");
	}
	struct resbuf scale;
	ads_getvar("LTSCALE", &scale);
	TitleHeight = TitleHeight * scale.resval.rreal;
	TextHeight = TextHeight * scale.resval.rreal;
	double TEXTMARGIN = TextHeight, TITLEMARGIN = TitleHeight;
	double LineDist = TextHeight + TEXTMARGIN; //줄간격
	ads_point bpt, pt, tpt, ipt;
	int status = ads_getpoint(NULL, "\n삽입점: ", bpt);
	ads_point_set(bpt, ipt);
	if (status != RTNORM) return;

	//////각 글자들의 길이를 측정하고, 각 셀의 너비를 결정한다
	double sWidth = GetTextWidth(sSymbol, TitleHeight, TitleStyle);
	if (sWidth <= 0.0) {
		ads_printf("\n<*WARNING*> 해당 폰트가 없습니다. STANDARD로 작업합니다.");
		sprintf(TitleStyle, "STANDARD");
		sWidth = GetTextWidth(sSymbol, TitleHeight, TitleStyle);
	}
	double nWidth = GetTextWidth(sName, TitleHeight, TitleStyle);
	double tWidth = GetTextWidth(sCount, TitleHeight, TitleStyle);
	double cWidth = GetTextWidth(sComment, TitleHeight, TitleStyle);
	POS = SC.GetHeadPosition();
	while (POS) {
		SI = SC.GetNext(POS);
		SI->hWidth = GetTextWidth(SI->HanName, TextHeight, TextStyle);
		if (SI->hWidth <= 0.0) {
			ads_printf("\n<*WARNING*> 해당 폰트가 없습니다. STANDARD로 작업합니다.");
			sprintf(TextStyle, "STANDARD");
			SI->hWidth = GetTextWidth(SI->HanName, TextHeight, TextStyle);
		}
		SI->eWidth = GetTextWidth(SI->EngName, TextHeight, TextStyle);
		SI->cWidth = GetTextWidth(SI->Comment, TextHeight, TextStyle);
		if (nWidth < (Language ? SI->eWidth : SI->hWidth)) 
			nWidth = Language ? SI->eWidth : SI->hWidth;
		if (cWidth < SI->cWidth) cWidth = SI->cWidth;
		CString Num;
		Num.Format("%d", SI->count);
		double width = GetTextWidth(Num, TextHeight, TextStyle);
		if (tWidth < width) tWidth = width;
	}
	
	////////////
	sWidth += TITLEMARGIN;
	nWidth += TITLEMARGIN;
	tWidth += TITLEMARGIN;
	cWidth += TITLEMARGIN;
	/////////////
	ads_command(RTSTR, "_undo", RTSTR, "begin", 0);
	//"범례" 쓰기
	ads_ssadd(NULL, NULL, ssname);

	ads_polar(bpt, -PI/2, TitleHeight, bpt);
	AcDbText *pText=NULL;
	pText = new AcDbText(asPnt3d(bpt),
					sTitle,
					getTextStyleId(TitleStyle),
					TitleHeight);
	pText->setLayer("0");
	postToDb(pText, objId);
	pText->close();
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	ads_polar(bpt, -PI/2, TITLEMARGIN/2, bpt); //표가 그려질 첫 위치
	double DOUBLELINEGAP = TITLEMARGIN/10;
	double TableWidth = sWidth+nWidth+tWidth;
	if (Comment) TableWidth += cWidth;
	double TableHeight = TitleHeight+TITLEMARGIN+DOUBLELINEGAP;
	TableHeight += SC.GetCount() * LineDist;
	
	ads_point_set(bpt, pt);
	//make Horizental Line
	objId = MakeLine(pt, TableWidth, 1);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	ads_polar(pt, -PI/2, TitleHeight+TITLEMARGIN, pt); 
	objId = MakeLine(pt, TableWidth, 1);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	ads_polar(pt, -PI/2, DOUBLELINEGAP, pt); 
	objId = MakeLine(pt, TableWidth, 1); //표제와 내용사이의 두줄
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	for (i=0; i<SC.GetCount(); i++) {
		ads_polar(pt, -PI/2, TextHeight+TEXTMARGIN, pt);
		objId = MakeLine(pt, TableWidth, 1);
		acdbGetAdsName(ename, objId);
		ads_ssadd(ename, ssname, ssname);
	}
	//make Vertical Line & draw Table Title
	double cellHeight = TitleHeight+TITLEMARGIN;
	ads_point_set(bpt, pt);
	ads_polar(pt, -PI/2, cellHeight, tpt);
	objId = MakeLine(pt, TableHeight, 0);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	objId = MakeText(tpt, sSymbol, TitleStyle, 1, TitleHeight, TitleLayer, TitleColor, cellHeight, sWidth);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);

	ads_polar(pt, 0, sWidth, pt);
	ads_polar(pt, -PI/2, cellHeight, tpt);
	objId = MakeLine(pt, TableHeight, 0);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	objId = MakeText(tpt, sName, TitleStyle, 1, TitleHeight, TitleLayer, TitleColor, cellHeight, nWidth);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);

	ads_polar(pt, 0, nWidth, pt);
	ads_polar(pt, -PI/2, cellHeight, tpt);
	objId = MakeLine(pt, TableHeight, 0);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	objId = MakeText(tpt, sCount, TitleStyle, 1, TitleHeight, TitleLayer, TitleColor, cellHeight, tWidth);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);

	ads_polar(pt, 0, tWidth, pt);
	ads_polar(pt, -PI/2, cellHeight, tpt);
	objId = MakeLine(pt, TableHeight, 0);
	acdbGetAdsName(ename, objId);
	ads_ssadd(ename, ssname, ssname);
	if (Comment) { //비고란을 그릴지 여부
		ads_polar(pt, 0, cWidth, pt);
		objId = MakeLine(pt, TableHeight, 0);
		acdbGetAdsName(ename, objId);
		ads_ssadd(ename, ssname, ssname);
		objId = MakeText(tpt, sComment, TitleStyle, 1, TitleHeight, TitleLayer, TitleColor, cellHeight, cWidth);
		acdbGetAdsName(ename, objId);
		ads_ssadd(ename, ssname, ssname);
	}
	//내용 쓰기
	ads_polar(bpt, -PI/2, cellHeight+DOUBLELINEGAP, pt);
	cellHeight = TextHeight+TEXTMARGIN;
	POS = SC.GetHeadPosition();
	while (POS) {
		SI = SC.GetNext(POS);
		ads_polar(pt, -PI/2, cellHeight, pt);
		ads_point_set(pt, tpt);
		
		//Draw Symbol....
		objId = InsertSymbolInCell(SI->Name, tpt, sWidth, cellHeight);//blockPt, TextHeight);
		acdbGetAdsName(ename, objId);
		ads_ssadd(ename, ssname, ssname);
		
		//Draw Symbol Name
		ads_polar(tpt, 0, sWidth, tpt);
		if (Language==0)
			objId = MakeText(tpt, SI->HanName, TextStyle, 0, TextHeight, TextLayer, TextColor, cellHeight, nWidth);
		else objId = MakeText(tpt, SI->EngName, TextStyle, 0, TextHeight, TextLayer, TextColor, cellHeight, nWidth);
		acdbGetAdsName(ename, objId);
		ads_ssadd(ename, ssname, ssname);

		//Draw Symbol Count
		ads_polar(tpt, 0, nWidth, tpt);
		CString Num;
		Num.Format("%d", SI->count);
		objId = MakeText(tpt, Num, TextStyle, 1, TextHeight, TextLayer, TextColor, cellHeight, tWidth);
		acdbGetAdsName(ename, objId);
		ads_ssadd(ename, ssname, ssname);

		//Draw Symbol Comment
		ads_polar(tpt, 0, tWidth, tpt);
		if (Comment) {
			objId = MakeText(tpt, SI->Comment, TextStyle, 0, TextHeight, TextLayer, TextColor, cellHeight, cWidth);
			acdbGetAdsName(ename, objId);
			ads_ssadd(ename, ssname, ssname);
		}
	}
	ads_point lpt;
	DragEntitiesProc(ssname, ipt, lpt, NORMAL_CURSOR, DRAG_MOVE);
	ads_ssfree(ssname);
	
	///////제거//////////////////////////////////////////////
	POS = SC.GetHeadPosition();
	while (POS) delete SC.GetNext(POS);
	SC.RemoveAll();

	ads_command(RTSTR, "_undo", RTSTR, "end", 0);
}

double GetTextWidth(CString text, double TextHeight, CString style)
{
	if (text.IsEmpty()) return 0;
	AcDbMText *pText = new AcDbMText;
	pText->setContents(text.GetBuffer(text.GetLength()));
	pText->setTextHeight(TextHeight);
	AcDbObjectId objId = getTextStyleId(style); 
	pText->setTextStyle(objId);
	double width = pText->actualWidth();
	delete pText; 
	return width;
}

void MakeSymbolList(CString WorkPath, CStringList& SymbolList)
{
	CFileFind fd;					//CFileFind 객체선언..
	CString directory;
	
	if (WorkPath.Right(1) != "\\")
		directory = WorkPath+"\\*.dwg";
	else directory = WorkPath+"*.dwg";
	BOOL CheckPtr = fd.FindFile(directory);

	while (CheckPtr)	{
	  CheckPtr=fd.FindNextFile();
	  SymbolList.AddTail(fd.GetFileTitle());//특정directory있는 모든dwg파일을 때려넣는다.
	}
}

//해당 조명심볼의 정보를 읽어 들인다.
void LoadSymbolInfo(CString WorkPath, CString SymbolName, CString& HanName, CString& EngName, CString& Comment)
{
	CString datafile;
	if (WorkPath.Right(1) == "\\")
		datafile = WorkPath+SymbolName+".LSI"; //Light Symbol Information
	else datafile = WorkPath+"\\"+SymbolName+".LSI"; //Light Symbol Information
	CFileFind ff;
	if (!ff.FindFile(datafile)) return;

TRY {    
	CFile loadfile(datafile, CFile::modeRead);
	CArchive ar(&loadfile, CArchive::load, 4096, NULL);

	ar >> HanName;
	ar >> EngName;
	ar >> Comment;

	ar.Close();
	loadfile.Close();
}	
CATCH( CFileException, e) {    
	CString msg;

	TCHAR error[1024];
	e->GetErrorMessage(error, 1024);
	msg.Format("화일 오류\n%s", error);
	AfxMessageBox(msg, MB_ICONSTOP);
}
END_CATCH
	
	//비고란에 들어있는 New Line Code는 삭제한다.
	int index;
	while ((index = Comment.Find("\r\n")) != -1) {
		Comment.SetAt(index++, ' ');
		Comment.SetAt(index, ' ');
	}
}

//문자를 주어진 높이와 정렬을 이용해서 Cell 안에 위치시켜준다
//bpt는 좌하단점임.
AcDbObjectId MakeText(ads_point bpt, CString text, CString style, int Align, 
					  double height, char LN[256], int LC, 
					  double cellHeight, double cellWidth)
{
	ads_point ipt;
	ads_point_set(bpt, ipt);
	ads_polar(ipt, PI/2, cellHeight/2, ipt); //Vertical Middle Point
	double width = GetTextWidth(text, height, style);
	switch (Align) {
	case 0 : //left
		ads_polar(ipt, 0, height*0.4, ipt);	break;
	case 1 : //center
		ads_polar(ipt, 0, cellWidth/2, ipt);	break;
	case 2 : //right
		ads_polar(ipt, 0, cellWidth-height*0.4, ipt);	break;
	}
	AcDbText *pText=NULL;
	AcDbObjectId objId;
	objId = getTextStyleId(style);
	pText = new AcDbText(asPnt3d(ipt),
					text,
					objId,
					height);
	switch (Align) {
	case 0 : pText->setHorizontalMode(AcDb::kTextLeft); break;
	case 1 : pText->setHorizontalMode(AcDb::kTextCenter); break;
	case 2 : pText->setHorizontalMode(AcDb::kTextRight); break;
	}
	pText->setVerticalMode(AcDb::kTextVertMid); 
	pText->setAlignmentPoint(asPnt3d(ipt));
	pText->setLayer(LN);
	pText->setColorIndex(LC);
	
	postToDb(pText, objId);
	pText->close();
	return objId;
}

//주어진 점을 기준으로 거리만큼 띄어진 선을 생성해서 추가한다. 
//mode : 1-수평선 생성  0-수직선 생성
AcDbObjectId MakeLine(ads_point spt, double dist, int mode)
{
	ads_point ept;
	if (mode) ads_polar(spt, 0, dist, ept);
	else ads_polar(spt, -PI/2, dist, ept);
	AcDbLine *pLine = new AcDbLine(asPnt3d(spt), asPnt3d(ept));
	pLine->setLayer("0");
	AcDbObjectId objId;
	postToDb(pLine, objId);
	pLine->close();
	return objId;
}

//lbt : left bottom point
AcDbObjectId InsertSymbolInCell(CString Name, ads_point lbt, double width, double height)
{
	AcDbObjectId objId;
	objId = InsertBlock(Name, AcGePoint3d(0, 0, 0), _T("0"), 256);
	AcDbEntity *pEnt=NULL;
	if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)!=Acad::eOk) return NULL;
	AcDbExtents EXT;
	pEnt->getGeomExtents(EXT);
	pEnt->erase();
	pEnt->close();
	AcGeVector3d vPt = EXT.maxPoint() - EXT.minPoint();
	//double scale = ((vPt.x > vPt.y) ? width : height) / ((vPt.x > vPt.y) ? vPt.x : vPt.y);
	double scale;
	{
		double SX = width/vPt.x;
		double SY = height/vPt.y;
		if (SX < SY) scale = SX;
		else scale = SY;
	}
	scale = scale * 0.8;
	objId = InsertBlock(Name, AcGePoint3d(0, 0, 0), _T("0"), 256, AcGeScale3d(scale, scale, 1));
	if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)!=Acad::eOk) return NULL;
	pEnt->getGeomExtents(EXT);
	pEnt->close();
	addXdata(objId, _T("XDATA"), _T("LIGHT"));
	ads_name ename;
	acdbGetAdsName(ename, objId);
	vPt = EXT.maxPoint() - EXT.minPoint();
	ads_point ipt;
	ads_polar(lbt, 0, (width-vPt.x)/2, ipt);
	ads_polar(ipt, PI/2, (height-vPt.y)/2, ipt);
	struct resbuf osmode;
	ads_getvar("OSMODE", &osmode);
	ads_command(RTSTR, "OSMODE", RTSHORT, 0, 0);
	ads_command(RTSTR, "_move", RTENAME, ename, RTSTR, "", RTPOINT, asDblArray(EXT.minPoint()),
		RTPOINT, ipt, 0);
	ads_setvar("OSMODE", &osmode);
	
	return objId;
}
/*------------------------------------------------------------------------------*/