#include "stdafx.h"
#include "CpWallHatchInfo.h"

CWallHatchInfoList::~CWallHatchInfoList()
{
	POSITION pos;		

	pos=m_whdInfoList.GetHeadPosition();

	while(pos){
		CWallHatchInfo* pInfo=(CWallHatchInfo*)m_whdInfoList.GetNext(pos);
		if(pInfo!=NULL){
			RemoveAllList(pInfo->m_hatchList); 
			delete pInfo;
		}
	}

	m_whdInfoList.RemoveAll();
}


void CWallHatchInfoList::AddWallType(CString strName)
{
	CWallHatchInfo* pInfo=new CWallHatchInfo;
	pInfo->m_strWallName =strName;	
	m_whdInfoList.AddTail(pInfo);
}

void CWallHatchInfoList::AddHatchInfo(int index,CString strHatchName,CString strLayer,int nColor,double scale)
{
	CWallHatchInfo* pWall=(CWallHatchInfo*)GetListItem(index);

	if(pWall!=NULL){
		CHatchInfo* pInfo=new CHatchInfo;

		pInfo->m_strHatchName =strHatchName;
		pInfo->m_strLayer =strLayer;
		pInfo->m_nColor = nColor;
		pInfo->m_dScale = scale;

		pWall->m_hatchList.AddTail(pInfo);	
	}
}

CWallHatchInfo* CWallHatchInfoList::GetListItem(int index)
{
	POSITION pos;
	pos=m_whdInfoList.FindIndex(index);
	if(pos==NULL) return NULL;

	CWallHatchInfo* pInfo=(CWallHatchInfo*)m_whdInfoList.GetAt(pos);

	return pInfo;
}

CHatchInfo* CWallHatchInfoList::GetHatchListItem(int widx,int hidx)
{
	CWallHatchInfo* pWall=(CWallHatchInfo*)GetListItem(widx);
	if(pWall!=NULL){
		POSITION pos;
		pos=pWall->m_hatchList.FindIndex(hidx);
		
		CHatchInfo* pInfo=(CHatchInfo*)pWall->m_hatchList.GetAt(pos);
		
		return pInfo;

	}
	return NULL;
}


void CWallHatchInfoList::RemoveAllList(CObList& obList)
{
	POSITION pos;		

	pos=obList.GetHeadPosition();

	while(pos){
		CObject* pItem=(CObject*)obList.GetNext(pos);
		if(pItem!=NULL) delete pItem;
	}

	obList.RemoveAll();
}

void CWallHatchInfoList::RemoveAt(int widx)
{	
	POSITION pos;
	pos=m_whdInfoList.FindIndex(widx);
	if(pos==NULL) return;

	CWallHatchInfo* pInfo=(CWallHatchInfo*)m_whdInfoList.GetAt(pos);
	if(pInfo!=NULL){
		RemoveAllList(pInfo->m_hatchList);
		
		delete pInfo;
		m_whdInfoList.RemoveAt(pos); 
	}
}

void CWallHatchInfoList::RemoveAt(int widx,int hidx)
{	
	CWallHatchInfo* pWall=(CWallHatchInfo*)GetListItem(widx);

	if(pWall!=NULL){
		POSITION pos;
		pos=pWall->m_hatchList.FindIndex(hidx);
		if(pos==NULL) return;

		CHatchInfo* pInfo=(CHatchInfo*)pWall->m_hatchList.GetAt(pos);
		if(pInfo!=NULL){
			delete pInfo;
		}
		pWall->m_hatchList.RemoveAt(pos);		
	}
}

void CWallHatchInfoList::CopyItem(int widx)
{
	CWallHatchInfo* pWall=(CWallHatchInfo*)GetListItem(widx);
	if(pWall==NULL) return;
	
	CWallHatchInfo* pNewWall=new CWallHatchInfo;
	pNewWall->m_strWallName =pWall->m_strWallName;

	POSITION pos;		

	pos=pWall->m_hatchList.GetHeadPosition();

	while(pos){
		CHatchInfo* pInfo=(CHatchInfo*)pWall->m_hatchList.GetNext(pos);
		if(pInfo!=NULL){
			
			CHatchInfo* pNewInfo=new CHatchInfo;

			pNewInfo->m_strHatchName = pInfo->m_strHatchName;
			pNewInfo->m_strLayer = pInfo->m_strLayer;
			pNewInfo->m_nColor =  pInfo->m_nColor;
			pNewInfo->m_dScale =  pInfo->m_dScale;


			pNewWall->m_hatchList.AddTail(pNewInfo);	
		}
	}
	m_whdInfoList.AddTail(pNewWall);

}


void CWallHatchInfoList::CopyItem(int widx,int hidx)
{
	CHatchInfo* pInfo=(CHatchInfo*)GetHatchListItem(widx,hidx);
	if(pInfo!=NULL){
		AddHatchInfo(widx,pInfo->m_strHatchName,pInfo->m_strLayer,pInfo->m_nColor,pInfo->m_dScale);   		
	}
}


void CWallHatchInfoList::SaveData(CString strFile)
{
	FILE* fp;
	TCHAR buffer[100];	 
	int index=0;

	CString strFileName= acpxDataLocation(8) + _T("\\whd.dat"); 
	
	if(fp = _tfopen((LPCTSTR)strFileName,_T("w"))){ 
		POSITION pos1,pos2;		

		pos1=m_whdInfoList.GetHeadPosition();

		while(pos1){
			CWallHatchInfo* pWall=(CWallHatchInfo*)m_whdInfoList.GetNext(pos1);
			if(pWall!=NULL){
				_stprintf(buffer,_T("*%s\n"),(LPCTSTR)pWall->m_strWallName);  
				_fputts(buffer,fp); 

				pos2=pWall->m_hatchList.GetHeadPosition();
				while(pos2){
					CHatchInfo* pInfo=(CHatchInfo*)pWall->m_hatchList.GetNext(pos2);
					if(pInfo!=NULL){
						_stprintf(buffer,_T("%s,%s,%d,%f\n"),pInfo->m_strHatchName,pInfo->m_strLayer,pInfo->m_nColor,pInfo->m_dScale);  
						_fputts(buffer,fp); 
					}
				}				
			}
		}

		fclose(fp);
	}
}