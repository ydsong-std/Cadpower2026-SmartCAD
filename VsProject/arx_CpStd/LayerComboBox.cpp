// LayerComboBox.cpp : implementation file
//

#include "stdafx.h"

//#include <fstream.h>	//-- by iknow... 2006.5.12 --//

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
