#include "stdafx.h"
#include "PlotData.h"





LPCTSTR BooleanArray[] =
{
	_T("N"),  // Unicode 2006.05	
		_T("Y"),  // Unicode 2006.05	
		NULL,
};

LPCTSTR PlotTypeArray[] =		//-- by iknow... 2005.9.21 --//
{
	_T("화면"),  // Unicode 2006.05	
		_T("범위"),  // Unicode 2006.05	
		_T("한계"),
		_T("지정문자 포함 배치"),  // Unicode 2006.05	
		_T("전체배치"),  // Unicode 2006.05	
		_T("지정문자 포함 뷰"),  // Unicode 2006.05	
		_T("전체뷰"),  // Unicode 2006.05	
		_T("출력 전용 뷰"),  // Unicode 2006.05	
		_T("지정 도면폼블록"),  // Unicode 2006.05	
		NULL,
};

LPCTSTR PlotRotationArray[] = 
{
	_T("0'"),  // Unicode 2006.05	
		_T("90'"),  // Unicode 2006.05	
		_T("180'"),  // Unicode 2006.05	
		_T("270'"),  // Unicode 2006.05	
		NULL,
};

PlotScaleTag PlotScaleArray[] = 
{
	{ _T("사용자 화"), -1, -1 },  // Unicode 2006.05	
	{ _T("1/128\"= 1'"), 0.007813, 12 },  // Unicode 2006.05	
	{ _T("1/64\"= 1'"), 0.01563, 12 },  // Unicode 2006.05	
	{ _T("1/32\"= 1'"), 0.03125, 12 },  // Unicode 2006.05	
	{ _T("1/16\"= 1'"), 0.0625, 12 },  // Unicode 2006.05	
	{ _T("3/32\"= 1'"), 0.09375, 12 },  // Unicode 2006.05	
	{ _T("1/8\" = 1'"), 0.125, 12 },  // Unicode 2006.05	
	{ _T("3/16\"= 1'"), 0.1875, 12 },  // Unicode 2006.05	
	{ _T("1/4\" = 1'"), 0.25, 12 },  // Unicode 2006.05	
	{ _T("3/8\" = 1'"), 0.375, 12 },  // Unicode 2006.05	
	{ _T("1/2\" = 1'"), 0.5, 12 },  // Unicode 2006.05	
	{ _T("3/4\" = 1'"), 0.75, 12 },  // Unicode 2006.05	
	{ _T("1\"= 1'"), 1, 12 },  // Unicode 2006.05	
	{ _T("3\"= 1'"), 3, 12 },  // Unicode 2006.05	
	{ _T("6\"= 1'"), 6, 12 },  // Unicode 2006.05	
	{ _T("1'= 1'"), 1, 1 },  // Unicode 2006.05	
	{ _T("1:1"), 1, 1 },  // Unicode 2006.05	
	{ _T("1:2"), 1, 2 },  // Unicode 2006.05	
	{ _T("1:4"), 1, 4 },  // Unicode 2006.05	
	{ _T("1:5"), 1, 5 },  // Unicode 2006.05
	{ _T("1:8"), 1, 8 },  // Unicode 2006.05	
	{ _T("1:10"), 1, 10 },  // Unicode 2006.05	
	{ _T("1:16"), 1, 16 },  // Unicode 2006.05	
	{ _T("1:20"), 1, 20 },  // Unicode 2006.05	
	{ _T("1:30"), 1, 30 },  // Unicode 2006.05	
	{ _T("1:40"), 1, 40 },  // Unicode 2006.05	
	{ _T("1:50"), 1, 50 },  // Unicode 2006.05	
	{ _T("1:100"), 1, 100 },  // Unicode 2006.05	
	{ _T("2:1"), 2, 1 },  // Unicode 2006.05	
	{ _T("4:1"), 4, 1 },  // Unicode 2006.05	
	{ _T("8:1"), 8, 1 },  // Unicode 2006.05	
	{ _T("10:1"), 10, 1 },  // Unicode 2006.05	
	{ _T("100:1"), 100, 1 },  // Unicode 2006.05	
	{ _T("1000:1"), 1000, 1},  // Unicode 2006.05	
	{ 0, 0, 0},
};

//////////////////////////////////////////////////////////////////////////



double GetStrUnitScale(const PLOTITEM& rItem)
{
	int nPos = rItem.strScale.Find(_T(':'));  // Unicode 2006.05	
	if (nPos==-1)	return 0;
	return _tstof(rItem.strScale.Left(nPos));		// replace  _tstof  for vc6     // Unicode 2006.05	
}

double GetStrMediaScale(const PLOTITEM& rItem)
{
	int nPos = rItem.strScale.Find(_T(':'))+1;  // Unicode 2006.05	
	if (nPos==-1)	return 0;
	return _tstof(rItem.strScale.Mid(nPos));	// replace  _tstof  for vc6     // Unicode 2006.05	
}

CString GetStrCTB(const PLOTITEM& rItem)
{
	int nPos = rItem.strPlotStyle.Find(_T(':'));  // Unicode 2006.05	
	if (nPos==-1)	return CString(_T(""));
	return rItem.strPlotStyle.Left(nPos);
}

CString GetStrSTB(const PLOTITEM& rItem)
{
	int nPos = rItem.strPlotStyle.Find(_T(':'))+1;  // Unicode 2006.05	
	if (nPos==-1)	return CString(_T(""));
	return rItem.strPlotStyle.Mid(nPos);
}

bool IsStdScaleType(const PLOTITEM& rItem, AcDbPlotSettings::StdScaleType& eType)
{
	for (int i=1;(PlotScaleArray[i]).szScale;i++)
	{
		if (_tcsicmp((PlotScaleArray[i]).szScale, rItem.strScale)==0)
		{
			eType = static_cast<AcDbPlotSettings::StdScaleType>(i);
			return true;
		}
	}
	return false;
}

int GetExPlotType(const PLOTITEM& rItem)
{
	int nPos = rItem.strPlotType.Find(_T(':'));  // Unicode 2006.05	
	if (nPos==-1)	return -1;

	CString strType = rItem.strPlotType.Left(nPos);
	for (int i=0;;i++)
	{
		if (PlotTypeArray[i]==NULL)		break;
		if (_tcsicmp(PlotTypeArray[i], strType)==0)
			return i;
	}
	return -1;
}

void _strsplit(CString sdata, CStringArray& slist, TCHAR split, BOOL bTrim)
{
	int ipos;
	CString stok = _T("");
	slist.RemoveAll();
	while(true){
		ipos = sdata.Find(split);
		if (ipos==-1)
			break;
		stok = sdata.Left(ipos);
		if (bTrim)
			stok.TrimLeft();
		slist.Add(stok);
		sdata = sdata.Right( sdata.GetLength()-ipos-1 );
	}
	slist.Add(sdata);
}

AcDbPlotSettings::PlotType GetPlotType(const PLOTITEM& rItem)
{
	switch(GetExPlotType(rItem))
	{
	case 0:	return AcDbPlotSettings::kDisplay;
	case 1:	return AcDbPlotSettings::kExtents;
	case 2:	return AcDbPlotSettings::kLimits;
	case 3:
	case 4: return AcDbPlotSettings::kExtents;	//-- by iknow... 2005.10.14 --// kLayout->kExtents 로 수정해봄....
	case 5:	
	case 6:
	case 7:	return AcDbPlotSettings::kView;
	case 8:	return AcDbPlotSettings::kWindow;	// kWindow kExtents
	default:	
		return AcDbPlotSettings::kExtents;
	}
}

CString GetPlotTypeDetail(const PLOTITEM& rItem)
{
	int nPos = rItem.strPlotType.Find(_T(':'))+1;  // Unicode 2006.05	
	if (nPos==-1)	return CString(_T(""));
	return rItem.strPlotType.Mid(nPos);
}



//////////////////////////////////////////////////////////////////////////


CPlotDatabase::CPlotDatabase()
{
	//-- by iknow... 2005.10.21 --//	윈도 및 설치 에 따라 없기도 하여...//	sp1
	m_doc = CDOMDocumentClass::CreateXMLDOMDocument2();
//	m_doc = CDOMDocument40Class::CreateXMLDOMDocument2();

	m_doc.SetProperty(_T("SelectionLanguage"), _T("XPath"));
	m_doc.SetAsync(FALSE);
	m_doc.SetPreserveWhiteSpace(TRUE);

	m_nMaxGroupId = 1000;
	m_nMaxPlotId = 1000;
//	m_nMaxCmdId = 1000;
}

CPlotDatabase::~CPlotDatabase()
{
	
}

BOOL CPlotDatabase::Load(LPCTSTR lpszPath, LPCTSTR lpszFile)
{		
	m_strPath = lpszPath;
	m_strFile.Format(_T("%s%s"),lpszPath,lpszFile);
	
	if(!m_doc.Load((LPCTSTR)m_strFile)){
		CXMLDOMParseError	Error(m_doc.GetParseError());		
		CString strError;

		strError.Format(_T("%s : %d : %s"),(LPCTSTR)Error.GetUrl(),Error.GetLine(), (LPCTSTR)Error.GetReason());  // Unicode 2006.05	
		AfxMessageBox(strError);

		CString strNewId, strFile;
		CXMLDOMNode nodeRoot = m_doc.AppendChild(m_doc.CreateElement(_T("project")));  // Unicode 2006.05	
		if(nodeRoot)
		{
			CXMLDOMElement newNode = m_doc.CreateElement(_T("group"));  // Unicode 2006.05	
			strNewId.Format(_T("G%d"), ++m_nMaxGroupId);  // Unicode 2006.05	
			newNode.SetAttribute(_T("id"), (LPCTSTR)strNewId);  // Unicode 2006.05	
			newNode.SetAttribute(_T("name"), _T("기본 그룹"));  // Unicode 2006.05	

			CXMLDOMNode nodeGroup = nodeRoot.AppendChild(newNode);
			if(nodeGroup)
			{
				CXMLDOMElement newNode = m_doc.CreateElement(_T("plot"));  // Unicode 2006.05			
				strNewId.Format(_T("P%d"),++m_nMaxPlotId);  // Unicode 2006.05	
				newNode.SetAttribute(_T("id"), (LPCTSTR)strNewId);  // Unicode 2006.05	
				newNode.SetAttribute(_T("name"), _T("기본 목록"));  // Unicode 2006.05	
				strFile.Format(_T("%s.ppl"),strNewId);  // Unicode 2006.05	
				newNode.SetAttribute(_T("file"), (LPCTSTR)strFile);  // Unicode 2006.05	

				nodeGroup.AppendChild(newNode);
			}
		}
		m_doc.Save((LPCTSTR)m_strFile);
		return FALSE;
	}
	return TRUE;	
}

BOOL CPlotDatabase::Save(HTREEITEM hItem, CPlotItemList& itemList)
{
	m_doc.Save((LPCTSTR)m_strFile);

	// 지정 노드 찾아서...
	CString strId, strExpr, strFile;
	strId = m_tidMap[hItem];
	strExpr.Format(_T("//*[@id = \"%s\"]"),strId);  // Unicode 2006.05	

	CXMLDOMNode itemNode(m_doc.SelectSingleNode(strExpr));	
	if(itemNode==NULL)		return FALSE;
	if (itemNode.GetNodeName().CompareNoCase(_T("group"))==0)	return FALSE;  // Unicode 2006.05	

	strId.MakeUpper();
	strFile = m_strPath;
	if(strId[0] == _T('P'))		 strFile += strId+_T(".ppl");  // Unicode 2006.05	

	return SavePlotItemFile(strFile, itemList);
}

void CPlotDatabase::ShowData(CTreeCtrl* pTree)
{
	if(pTree==NULL) return;

	HTREEITEM hRoot = pTree->GetRootItem();
	CXMLDOMNodeList childList = m_doc.SelectSingleNode(_T("//project")).GetChildNodes();  // Unicode 2006.05	
	
	for (int i = 0; i < childList.GetLength(); i++)
	{
		CXMLDOMNode	Node(childList.GetItem(i));
		ShowNodeData(pTree,hRoot,Node);		
	}
}

void CPlotDatabase::ShowNodeData(CTreeCtrl* pTree, HTREEITEM hParent, CXMLDOMNode& Node)
{
	CString strNodeName,strText,strId;
	HTREEITEM hItem;

	strNodeName = Node.GetNodeName();
	strText = Node.GetAttributes().GetNamedItem(_T("name")).GetText();
	strId =	Node.GetAttributes().GetNamedItem(_T("id")).GetText();	
	
	int nID = _ttoi((LPCTSTR)strId.Mid(1));  // Unicode 2006.05	

	if(strNodeName.CompareNoCase(_T("group"))==0){
		hItem = pTree->InsertItem(strText, 1, 2, hParent);
		m_tidMap[hItem] = strId;
		
		m_nMaxGroupId = nID;

		CXMLDOMNodeList childList = Node.GetChildNodes();
	
		for (int i = 0; i < childList.GetLength(); i++)
		{
			CXMLDOMNode	cNode(childList.GetItem(i));
			ShowNodeData(pTree,hItem,cNode);			
		}		
	}
	else if(strNodeName.CompareNoCase(_T("plot"))==0)  // Unicode 2006.05	
	{
		hItem = pTree->InsertItem(strText, 3, 3, hParent);
		m_tidMap[hItem] = strId;

		m_nMaxPlotId = nID;
	}
}

BOOL CPlotDatabase::GetPlotItemList(HTREEITEM hItem, CPlotItemList& itemList)
{
	CString strId,strExpr,strFile;

	strId = m_tidMap[hItem];

	strExpr.Format(_T("//*[@id = \"%s\"]"),strId);  // Unicode 2006.05	

	CXMLDOMNode itemNode(m_doc.SelectSingleNode(strExpr));	
	if(itemNode ==NULL) return FALSE;
	
	strId.MakeUpper();

	strFile = m_strPath;

	if(strId[0] == _T('P'))		 strFile += strId+_T(".ppl");  // Unicode 2006.05	
	//else if(strId[0] == 'C') strFile += strId+".cst";

	if(!ReadPlotItemFile(strFile, itemList))	return FALSE;
	
	//CString strText = tnode.GetAttributes().GetNamedItem(_T("name")).GetText();
	return TRUE;
}


//-- by iknow... 2006.10.19 --// unicode, ascii 동시사용을 위해..
BOOL CPlotDatabase::SavePlotItemFile(CString strFile, CPlotItemList& itemList)
{
	FILE* fp;
	TCHAR szLine[1024] = {0};

	fp = _tfopen((LPCTSTR)strFile,_T("w"));  // Unicode 2006.05	
	if(fp==NULL) return NULL;

	if (itemList.size()<1)
	{
		fclose(fp);
		return TRUE;
	}

	CPlotItemListIter Iter;
	for(Iter = itemList.begin();Iter!=itemList.end();Iter++)
	{
		PLOTITEM* pItem = *Iter;
		_stprintf(szLine, _T("%d|%s|%s|%s|%s|%s|%s|%s|%s|%s|%f|%f|%s|%d\n"),  // Unicode 2006.05	
			pItem->nItemState,
			pItem->strFileName,
			pItem->strDevice,
			pItem->strMediaName,
			pItem->strPlotType,
			BooleanArray[pItem->bScaleToFit],
			pItem->strScale,
			BooleanArray[pItem->bLineWeight],
			pItem->strPlotStyle,
			BooleanArray[pItem->bCenter],
			pItem->dOffsetX,
			pItem->dOffsetY,
			PlotRotationArray[pItem->nRotation],
			pItem->nCopies);
//-- by iknow... 2006.10.19 --//
		fputs(CT2A(szLine), fp);
		//_fputts(szLine, fp);
//
	}
	fclose(fp);
	return TRUE;
}


//-- by iknow... 2006.10.19 --// unicode, ascii 동시사용을 위해..
BOOL CPlotDatabase::ReadPlotItemFile(CString strFile, CPlotItemList& itemList)
{
	FILE* fp;
	char szLine[1024] = {0};

	fp = _tfopen((LPCTSTR)strFile,_T("r"));  // Unicode 2006.05	
	if(fp==NULL) return NULL;
	
	for(;;)
	{
		memset(szLine,0x0,1024);		
//-- by iknow... 2006.10.19 --//
		fgets(szLine,1024,fp);
		//_fgetts(szLine,500,fp);
//
		if(feof(fp)) break;

//-- by iknow... 2006.10.19 --// 
		//szLine[strlen(szLine)+1]= '\0';
		szLine[strlen(szLine)-1]=0x0;
		
		PLOTITEM* pItem = new PLOTITEM;
		GetFilePlotSetting(CA2T(szLine), pItem);
		
		itemList.push_back(pItem);	
	}
	fclose(fp);
	return TRUE;
}


void CPlotDatabase::GetFilePlotSetting(TCHAR* szLine, PLOTITEM* pItem)  // Unicode 2006.05	
{
	CStringArray toklist;
	_strsplit(szLine, toklist, _T('|'), false);
	
	for(int index = 0; index < toklist.GetSize(); index++)
	{
		const TCHAR* pTmp = NULL;  // Unicode 2006.05	
		switch(index)
		{			
		case 0:	pItem->nItemState = _ttoi(toklist.GetAt(0));	break;  // Unicode 2006.05	
		case 1:	pItem->strFileName = toklist.GetAt(1);			break;

		case 2: pItem->strDevice = toklist.GetAt(2);			break;

		case 3: pItem->strMediaName = toklist.GetAt(3);		break;
		case 4: pItem->strPlotType = toklist.GetAt(4);			break;

		case 5: pItem->bScaleToFit = (_tcsicmp(toklist.GetAt(5), BooleanArray[1])==0) ;	break;
		case 6: pItem->strScale    = toklist.GetAt(6);			break;
		case 7: pItem->bLineWeight = (_tcsicmp(toklist.GetAt(7), BooleanArray[1])==0) ;	break;

		case 8: pItem->strPlotStyle = toklist.GetAt(8);		break;
			
		case 9: pItem->bCenter = (_tcsicmp(toklist.GetAt(9), BooleanArray[1])==0) ;		break;
		case 10: pItem->dOffsetX = _tstof(toklist.GetAt(10));	break;	// replace  _tstof  for vc6   // Unicode 2006.05	
		case 11: pItem->dOffsetY = _tstof(toklist.GetAt(11));	break;	// replace  _tstof  for vc6   // Unicode 2006.05	

		case 12: 
			pTmp = toklist.GetAt(12); 
			for (int i=0;;i++)
			{
				if (PlotRotationArray[i]==NULL)	break;
				if (_tcsicmp(PlotRotationArray[i], pTmp)==0)
				{
					pItem->nRotation = i;
				}
			}
			break;
		case 13: pItem->nCopies = _ttoi(toklist.GetAt(13));		break;

		}	
	}

	//CToken tok((LPCTSTR)szLine, _T("|"));  // Unicode 2006.05	
	//TSTDSTRING token;

	//CString	szItemType,szItemId,szParentId,szRefItemId,szItemName;
	//CString	szCreator,szDate,szFlag,szItemSize;

	//int nCount=0;
	//while(tok.Next(token))
	//{
	//	const TCHAR* pTmp = NULL;  // Unicode 2006.05	
	//	switch(nCount)
	//	{			
	//	case 0:	pItem->nItemState = _ttoi(token.c_str());	break;  // Unicode 2006.05	
	//	case 1:	pItem->strFileName = token.c_str();			break;

	//	case 2: pItem->strDevice = token.c_str();			break;

	//	case 3: pItem->strMediaName = token.c_str();		break;
	//	case 4: pItem->strPlotType = token.c_str();			break;

	//	case 5: pItem->bScaleToFit = (_tcsicmp(token.c_str(), BooleanArray[1])==0) ;	break;
	//	case 6: pItem->strScale    = token.c_str();			break;
	//	case 7: pItem->bLineWeight = (_tcsicmp(token.c_str(), BooleanArray[1])==0) ;	break;

	//	case 8: pItem->strPlotStyle = token.c_str();		break;
	//		
	//	case 9: pItem->bCenter = (_tcsicmp(token.c_str(), BooleanArray[1])==0) ;		break;
	//	case 10: pItem->dOffsetX = _tstof(token.c_str());	break;	// replace  _tstof  for vc6   // Unicode 2006.05	
	//	case 11: pItem->dOffsetY = _tstof(token.c_str());	break;	// replace  _tstof  for vc6   // Unicode 2006.05	

	//	case 12: 
	//		pTmp = token.c_str(); 
	//		for (int i=0;;i++)
	//		{
	//			if (PlotRotationArray[i]==NULL)	break;
	//			if (_tcsicmp(PlotRotationArray[i], pTmp)==0)
	//			{
	//				pItem->nRotation = i;
	//			}
	//		}
	//		break;
	//	case 13: pItem->nCopies = _ttoi(token.c_str());		break;

	//	}
	//	nCount++;
	//}
}

BOOL CPlotDatabase::DeleteNode(HTREEITEM hItem)
{
	CString strId,strExpr,strFile;
	strId = m_tidMap[hItem];

	strExpr.Format(_T("//*[@id = \"%s\"]"), strId);  // Unicode 2006.05	
	CXMLDOMNode itemNode(m_doc.SelectSingleNode(strExpr));	
	if(itemNode ==NULL) return FALSE;
	
//	itemNode.
	CXMLDOMNode parentNode = itemNode.GetParentNode();
	parentNode.RemoveChild(itemNode);

	strId.MakeUpper();
	strFile = m_strPath;
	if(strId[0] == _T('P'))	  // Unicode 2006.05		
		strFile += strId+_T(".ppl");  // Unicode 2006.05	
	m_tidMap.erase(hItem);
	::DeleteFile(strFile);	
	
	return TRUE;
}

BOOL CPlotDatabase::AddNode(HTREEITEM hParent,HTREEITEM hItem,LPCTSTR lpszTitle,int mode)
{
	CString strId,strExpr,strFile;
	CXMLDOMNode itemNode;

	if(hParent==NULL){
		itemNode = m_doc.SelectSingleNode(_T("//project"));  // Unicode 2006.05	
		if(itemNode ==NULL) return FALSE;
	}
	else{	
		strId = m_tidMap[hParent];

		strExpr.Format(_T("//*[@id = \"%s\"]"),strId);  // Unicode 2006.05	

		itemNode =m_doc.SelectSingleNode(strExpr);	
		if(itemNode ==NULL) return FALSE;
	}

	CXMLDOMElement	newNode;

	CString strNewId;
	if(mode ==0) //group
	{
		newNode = m_doc.CreateElement(_T("group"));	  // Unicode 2006.05		
		strNewId.Format(_T("G%d"),++m_nMaxGroupId);  // Unicode 2006.05	

		newNode.SetAttribute(_T("id"),(LPCTSTR)strNewId);  // Unicode 2006.05	
		newNode.SetAttribute(_T("name"),lpszTitle);  // Unicode 2006.05	
	}
	else if(mode ==1) //plot
	{
		newNode = m_doc.CreateElement(_T("plot"));	  // Unicode 2006.05		
		strNewId.Format(_T("P%d"),++m_nMaxPlotId);  // Unicode 2006.05	

		newNode.SetAttribute(_T("id"),(LPCTSTR)strNewId);  // Unicode 2006.05	
		newNode.SetAttribute(_T("name"),lpszTitle);  // Unicode 2006.05	

		strFile.Format(_T("%s.ppl"),strNewId);  // Unicode 2006.05	
		newNode.SetAttribute(_T("file"),(LPCTSTR)strFile);  // Unicode 2006.05	
	}
	//else if(mode ==2) //command
	//{
	//	newNode = m_doc.CreateElement("command");		
	//	strNewId.Format("C%d",++m_nMaxCmdId);

	//	newNode.SetAttribute("id",(LPCTSTR)strNewId);
	//	newNode.SetAttribute("name",lpszTitle);

	//	strFile.Format("%s.cst",strNewId);
	//	newNode.SetAttribute("file",(LPCTSTR)strFile);
	//}

	itemNode.AppendChild(newNode);
	m_tidMap[hItem] = strNewId;
	
	return TRUE;
}

BOOL CPlotDatabase::RenameNode(HTREEITEM hItem, LPCTSTR lpszText)
{
	CString strId,strExpr,strFile;

	strId = m_tidMap[hItem];

	strExpr.Format(_T("//*[@id = \"%s\"]"),strId);  // Unicode 2006.05	

	CXMLDOMNode itemNode=m_doc.SelectSingleNode(strExpr);	
	if(itemNode ==NULL) return FALSE;
	
	itemNode.GetAttributes().GetNamedItem(_T("name")).SetText(lpszText);  // Unicode 2006.05	

	return TRUE;
}
