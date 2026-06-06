// LayerComboBox.cpp : implementation file
//

#include "stdafx.h"
#include <fstream>	//-- by iknow... 2006.5.15 --//	//#include "fstream.h"
#include "LayerComboBox.h"



//#ifdef _DEBUG
//#define new DEBUG_NEW
//#undef THIS_FILE
//static char THIS_FILE[] = __FILE__;
//#endif


/////////////////////////////////////////////////////////////////////////////
// CLayerComboBox

CLayerComboBox::CLayerComboBox()
{
}

CLayerComboBox::~CLayerComboBox()
{
	m_LayerList.RemoveAll();
}


BEGIN_MESSAGE_MAP(CLayerComboBox, CComboBox)
	//{{AFX_MSG_MAP(CLayerComboBox)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLayerComboBox message handlers


void CLayerComboBox::Initialize(CString CurLayerName)
{

	tLAYER *layer=NULL;
	int bExist;
	tLAYER *pLayer=NULL;
	POSITION Pos;
	TCHAR Name[20];	
	TCHAR LineType[20];	
	int  Color;
	TCHAR Title[80];	
	
	m_LayerList.RemoveAll();


	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	AcDbLayerTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	}

	TCHAR* szName;	
	AcDbObjectId LtObjId;
	AcDbEntity* pLtEnt;
	AcDbLinetypeTableRecord* pLtRecord;
	AcCmColor color;
	AcDbLayerTableRecord* pRecord;

	for( ; !pIter->done(); pIter->step()) 
	{
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}

		memset(Title, _T('\0'), 80);	
		
		pRecord->getName(szName);
		_tcscpy(Name, szName);	
		free(szName);
		
		color = pRecord->color();
		Color = color.colorIndex();

		LtObjId = pRecord->linetypeObjectId();
		pRecord->close();

		es = acdbOpenAcDbEntity(pLtEnt, LtObjId, AcDb::kForRead);
		if (es == Acad::eOk) {
			pLtRecord = AcDbLinetypeTableRecord::cast(pLtEnt);
			pLtRecord->asciiDescription(szName);
			_tcscpy(LineType, szName);	
			pLtRecord->close();
			free(szName);
		}
		
		bExist = false;
		Pos = m_LayerList.GetHeadPosition();
		while (Pos) {
			layer = m_LayerList.GetNext(Pos);
			if (_tcsicmp(layer->Name, Name) == 0) {	
				bExist = true;
				break;
			}
		}
		if (bExist == false) {
			pLayer = new tLAYER;
			_tcscpy(pLayer->Title, Title);	
			_tcscpy(pLayer->Name, Name);	
			_tcscpy(pLayer->LineType, LineType);	
			pLayer->Color = Color;
			m_LayerList.AddTail(pLayer);
		}
	}
	delete pIter;
	pTable->close();


//-- by iknow... 2003.07.08 --//	기본 레이어 추가.
	CString csFilePath = acpxDataLocation(8);				
	if (csFilePath.Right(1) != _T("\\")) csFilePath += _T("\\");	
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile"));	
	if (!varLayerFile.Type()) {
		ads_printf(_T("\n<*ERROR*> 레이어 파일 이름이 유효하지 않습니다"));	
		return;
	}
	csFilePath += (const TCHAR*)varLayerFile;	
	csFilePath += _T(".lah");	

	CString csTitle;
	CString csLayerName;
	int iColor;
	CString csLineType;
	int id;

	if (!csFilePath.IsEmpty()) 
	{
		ifstream fin;
		fin.open(csFilePath);
		if (fin.good())
		{
			//-- by iknow... 2006.5.23 --// unicode 예외...
			USES_CONVERSION;
			char buf[100], ch;
			bool ok = true;
			while (ok)
			{
				fin.get(buf, 100).get(ch);
				if (strlen(buf) == 0) { ok = false; break; }
				SpliteString(CString(CA2T(buf)), csTitle, csLayerName, iColor, csLineType); 
				if (!csLayerName.IsEmpty())
				{
					id = FindString(-1, csLayerName);
					if (id == CB_ERR)
					{
//						id = AddString(csLayerName);
//						SetItemData(id, (DWORD_PTR)iColor);		//-- by iknow... 2007.5.2 --// x64 Migration

						bExist = false;
						Pos = m_LayerList.GetHeadPosition();
						while (Pos) {
							layer = m_LayerList.GetNext(Pos);
							if (_tcsicmp(layer->Name, csLayerName) == 0) {
								bExist = true;
								break;
							}
						}
						if (bExist == false) {
							pLayer = new tLAYER;
							_tcscpy(pLayer->Title, csTitle);
							_tcscpy(pLayer->Name, csLayerName);
							_tcscpy(pLayer->LineType, csLineType);
							pLayer->Color = iColor;
							m_LayerList.AddTail(pLayer);
						}

					}
				}
			}
			fin.close();
		}
	}

	Pos = m_LayerList.GetHeadPosition();
	
	while (Pos) {
		layer = m_LayerList.GetNext(Pos);
		AddString(layer->Name);
	}
	int index = FindString(-1, CurLayerName);
	if (index == CB_ERR) {
		index = FindString(-1, _T("0"));	
		if (index == CB_ERR) index = -1;
	} 
	if (index >=0) SetCurSel(index);
}

int CLayerComboBox::GetLayerNameColor(const TCHAR *LayerName)	
{
	int Color = 256;
	POSITION Pos = m_LayerList.GetHeadPosition();
	tLAYER *L=NULL;
	while (Pos) {
		L = m_LayerList.GetNext(Pos);
		if (_tcsicmp(L->Name, LayerName) == 0) {	
			Color = L->Color;
			break;
		}
	}
	return(Color);
}

void CLayerComboBox::SpliteString(CString csString,
								  CString &csTitle,
								  CString &csLayerName, 
								  int &iColor,
								  CString &csLineType) 
{
	csTitle.Empty();
	csLayerName.Empty();
	csLineType.Empty();
	iColor = 0;

	TCHAR *SourceStr = csString.GetBuffer(csString.GetLength());	
	int len = _tcslen(SourceStr);	
	if (len == 0) return;

	TCHAR szTitle[40];	
	TCHAR szName[40];	
	TCHAR szColor[20];	
	TCHAR szLine[20];	
	memset(szTitle, _T('\0'), 40);	
	memset(szName, _T('\0'), 40);	
	memset(szColor, _T('\0'), 20);	
	memset(szLine, _T('\0'), 20);	

	int i;
	for (i = 0; i < len; i++) {
		if (i < 36) szTitle[i] = SourceStr[i];
		else if (i >= 36 && i < 51) szName[i - 36] = SourceStr[i];
		else if (i >= 51 && i < 63) szColor[i - 51] = SourceStr[i];
		else if (i >= 63) szLine[i - 63] = SourceStr[i];
	}

	len = _tcslen(szTitle);	
	for (i = len - 1; i >= 0; i--) {
		if (szTitle[i] == _T(' ')) szTitle[i] = _T('\0');	
		else break;
	}

	len = _tcslen(szName);	
	for (i = len - 1; i >= 0; i--) {
		if (szName[i] == _T(' ')) szName[i] = _T('\0');	
		else break;
	}

	len = _tcslen(szColor);	
	for (i = len - 1; i >= 0; i--) {
		if (szColor[i] == _T(' ')) szColor[i] = _T('\0');	
		else break;
	}

	len = _tcslen(szLine);	
	for (i = len - 1; i >= 0; i--) {
		if (szLine[i] == _T(' ')) szLine[i] = _T('\0');	
		else break;
	}

	csTitle = szTitle;
	csLayerName = szName;
	csLineType = szLine;
	iColor = _ttoi(szColor);	

}