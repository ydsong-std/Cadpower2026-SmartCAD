#include "stdafx.h"
#include "CpReplaceTextDlg.h"

void TextNameChange();
void CpAddTextInfo(AcDbVoidPtrArray& textList,AcDbEntity* pEnt,CString strText,AcGePoint3d pt,AcDbExtents ext,BOOL bMtext,BOOL bBlock);
void CpFilterText(AcDbObjectIdArray& idArr,AcDbVoidPtrArray& textList);
void CpGetTextFromEntity(AcDbEntity* pEnt,AcDbVoidPtrArray& textList,BOOL bBlock);
void CpFilterBlockText(AcDbBlockReference* pBlockRef, AcDbVoidPtrArray& textList);
int	CpFindEndFormat(CString strText, int nStart);
void CpGetTextFromMtext(CPTEXTINFO* pInfo, AcDbMText* pText);
BOOL CpRenameTextEntity(AcDbObjectId eid,CString strText);
BOOL CpRenameMTextEntity(AcDbObjectId eid,CString strText);

void TextNameChange()
{
	AcDbObjectIdArray idArr,txtArr;
	
	if(!xacSelectEntList(_T("\n일괄 변경할 문자를 선택하세요:"),idArr)) return; 
		
	
	xacInit();
	CpReplaceTextDlg dlg;

	dlg.SetObjectList(idArr);

	for(;;){
		CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//

		if(dlg.DoModal()!=IDOK) return;

		if(dlg.GetMode()==1){
			AcDbObjectIdArray idArr1;

			if(xacSelectEntList(_T("\n일괄 변경할 문자를 선택하세요:"),idArr1)) 
			{
				dlg.AddObjectList(idArr1);
			}	
			continue;
		}
		break;
	}	
	xacReset();

}


void CpFilterText(AcDbObjectIdArray& idArr,AcDbVoidPtrArray& textList)
{
	for(int i=0;i<idArr.length();i++)
	{
		AcDbEntity *pEnt=NULL;
		acdbOpenObject(pEnt, idArr[i],AcDb::kForRead);

		if(pEnt==NULL) continue;
	
		CpGetTextFromEntity(pEnt,textList,FALSE);

		pEnt->close();		
	}	
}

void CpGetTextFromEntity(AcDbEntity* pEnt,AcDbVoidPtrArray& textList,BOOL bBlock)
{
	CString strText;

	AcDbExtents ext;
	pEnt->getGeomExtents(ext);	

	if (pEnt->isKindOf(AcDbText::desc())){
		AcDbText* pText =(AcDbText*)pEnt;					

		strText = pText->textString(); // x64...
		
		CpAddTextInfo(textList,pEnt,strText,pText->position(),ext,FALSE,bBlock);			
	}
/*	else if (pEnt->isKindOf(AcDbMText::desc())){
		AcDbMText* pText =(AcDbMText*)pEnt;			

		strText.Format("%s",pText->contents());
		CpAddTextInfo(textList,pEnt,strText,pText->location(),ext,TRUE,bBlock);			
	}
	*/
	else if(pEnt->isKindOf(AcDbBlockReference::desc())){
		AcDbBlockReference* pBlock =(AcDbBlockReference*)pEnt;
		CpFilterBlockText(pBlock,textList);
	}
}

void CpAddTextInfo(AcDbVoidPtrArray& textList,AcDbEntity* pEnt,CString strText,AcGePoint3d pt,AcDbExtents ext,BOOL bMtext,BOOL bBlock)
{
	CPTEXTINFO* pInfo = new CPTEXTINFO;

	if(bMtext==FALSE){	
		pInfo->strText = strText;
		pInfo->strNewText = strText;
	}

	pInfo->eid = pEnt->objectId();
	pInfo->bpt = pt;
	pInfo->ext = ext;
	pInfo->bMtext = bMtext;	
	pInfo->bBlock = bBlock;

	if(bMtext)	CpGetTextFromMtext(pInfo,(AcDbMText*)pEnt);

	textList.append(pInfo);
}

void CpGetTextFromMtext(CPTEXTINFO* pInfo, AcDbMText* pText)
{
	AcDbVoidPtrArray entArr;
	CString strSum,strBase;

	strBase = pText->contents(); // x64...
	pInfo->strBaseText = strBase;

	pText->explode(entArr);

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<entArr.length();i++)
	{
		AcDbText* pTemp = (AcDbText*)entArr[i];
		if(pTemp!=NULL){	
			CString strText;
			strText = pTemp->textString(); // x64...
			if(strText.CompareNoCase(_T("(null)"))==0) continue; 
			
			pInfo->strArr.Add(strText);
			pInfo->strNewArr.Add(strText);			
			pTemp->close();

			strSum += strText;
		}
	}
	
	pInfo->strText = strSum;
	pInfo->strNewText = strSum;

	for (i = 0; i < entArr.length(); i++) {
        delete (AcRxObject*)entArr[i];
    }
}

int	CpFindEndFormat(CString strText, int nStart)
{
	int pos1,pos2;

	pos1 = strText.Find(_T('\\'),nStart); 
	if(pos1>0) return pos1;

	pos2 = strText.Find(_T('}'),nStart); 
	if(pos2>0) return pos2;

	return -1;
}

void CpFilterBlockText(AcDbBlockReference* pBlockRef, AcDbVoidPtrArray& textList)
{
	AcDbBlockTableRecord* pBlockTableRecord = NULL;
       
    AcDbObjectId bId = pBlockRef->blockTableRecord();   

    if (acdbOpenObject(pBlockTableRecord, bId, AcDb::kForRead)!= Acad::eOk) return;
   
	AcDbBlockTableRecordIterator *pBlkTblRcdItr;
    pBlockTableRecord->newIterator(pBlkTblRcdItr);

    AcDbEntity *pEnt;	

    for (pBlkTblRcdItr->start(); !pBlkTblRcdItr->done(); pBlkTblRcdItr->step())
    {
		pEnt=NULL;
        pBlkTblRcdItr->getEntity(pEnt,AcDb::kForRead);
		if(pEnt==NULL) continue;

		CpGetTextFromEntity(pEnt,textList,TRUE);

        pEnt->close();
    }

    pBlockTableRecord->close();
    delete pBlkTblRcdItr;    

}


BOOL CpRenameTextEntity(AcDbObjectId eid,CString strText)
{
	AcDbText* pText;

	acdbOpenObject(pText,eid,AcDb::kForWrite);
	if(pText==NULL) return NULL;

	pText->setTextString((LPCTSTR)strText);
	pText->close();

	return TRUE;
}
BOOL CpRenameMTextEntity(AcDbObjectId eid,CString strText)
{
	AcDbMText* pText;

	acdbOpenObject(pText,eid,AcDb::kForWrite);
	if(pText==NULL) return NULL;

	pText->setContents((LPCTSTR)strText);
	pText->close();

	return TRUE;
}