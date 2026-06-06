#include "stdafx.h"
#include "ApXdata.h"


ApXdata::ApXdata()
{
	m_pObj=NULL;
	m_pLast=NULL;
	m_xData=NULL;
	m_nMode=0;
}

void ApXdata::SetAppName(TCHAR* appName)	
{
	m_strAppName = appName;		// x64...
}

void ApXdata::SetObjectId(AcDbObjectId objId)
{
	m_objId=objId;
}

//-- by iknow... 2006.6.11 --// unicode 지원
BOOL ApXdata::Open(int openMode)
{
	m_nMode=openMode;
	
	if(m_nMode==ApXdata::kForWrite){
		acdbOpenObject(m_pObj, m_objId,AcDb::kForWrite);			
		if(m_pObj==NULL) return FALSE;	

		m_xData = m_pObj->xData((LPCTSTR)m_strAppName);

		if (m_xData != NULL){   
			m_pLast=GetLast();			

		} else {        
			ads_regapp((LPCTSTR)m_strAppName);

			m_xData = ads_newrb(AcDb::kDxfRegAppName);
			m_pLast = m_xData;
			//-- by iknow... 2006.6.11 --// unicode 지원
			m_pLast->resval.rstring = (TCHAR*) malloc( (_tcslen(m_strAppName) + 1) * sizeof(TCHAR));
			_tcscpy(m_pLast->resval.rstring, m_strAppName);
		}
	}
	else if(m_nMode==ApXdata::kForRead){
		acdbOpenObject(m_pObj, m_objId,AcDb::kForRead);	
		if(m_pObj==NULL) return FALSE;	

		m_xData = m_pObj->xData((LPCTSTR)m_strAppName);
		if(m_xData==NULL) return FALSE;
		

	}
	return TRUE;
}

BOOL ApXdata::IsExistXdata()
{
	if(m_xData==m_pLast) return FALSE;

	return TRUE;
}

void ApXdata::RemoveXdata()
{
	struct resbuf* pTemp;

	if(m_xData==m_pLast) return;	

	pTemp=m_xData->rbnext;
	ads_relrb(pTemp);

	m_xData->rbnext=NULL;
	m_pLast = m_xData;
}

struct resbuf* ApXdata::GetLast()
{
	struct resbuf* pTemp;

	pTemp=m_xData;
	while(pTemp!=NULL){
		if(pTemp->rbnext==NULL) return pTemp;
		pTemp=pTemp->rbnext;
	}
	return NULL;
}
void ApXdata::Close()
{	
	if(m_nMode==ApXdata::kForWrite){
		if(m_pObj!=NULL){
			m_pObj->upgradeOpen();
			m_pObj->setXData(m_xData);        			
		}
	}
    ads_relrb(m_xData);
	if(m_pObj!=NULL) m_pObj->close();

	m_pObj=NULL;
	m_xData=NULL;
	m_pLast=NULL;
}

BOOL ApXdata::GetXdata(int nIndex,double& resVal)
{	
	struct resbuf *pTemp;
	int nCount=0;

	if (m_xData != NULL){        
		pTemp=m_xData;
		while(pTemp!=NULL){				
			if(nCount==nIndex){
				if(pTemp->restype==AcDb::kDxfXdReal){
					resVal=pTemp->resval.rreal;
					return TRUE;
				}
				else return FALSE;
			}
			pTemp=pTemp->rbnext;
			nCount++;
		}			
	}
	return FALSE;
}

struct resbuf* ApXdata::GetXdata()
{
	struct resbuf *pTemp,*plist,*clist,*pHead;
	int nCount=0;
	if (m_xData == NULL) return NULL;
	pTemp=m_xData;
	while(pTemp!=NULL){		
		switch(pTemp->restype){
		case AcDb::kDxfXdXCoord:
				plist=ads_buildlist(AcDb::kDxfXdXCoord,pTemp->resval.rpoint,0);
				break;
		case AcDb::kDxfXdReal:
				plist=ads_buildlist(AcDb::kDxfXdReal,pTemp->resval.rreal,0);
				break;
		case AcDb::kDxfXdInteger16:
				plist=ads_buildlist(AcDb::kDxfXdInteger16,pTemp->resval.rint,0);
				break;
		case AcDb::kDxfXdAsciiString:
				plist=ads_buildlist(AcDb::kDxfXdAsciiString,pTemp->resval.rstring,0);
				break;
		case AcDb::kDxfRegAppName:
				pTemp=pTemp->rbnext;
				continue;		
				break;				
		}
		if(nCount==0){
			pHead=plist;
			clist=plist;
		}
		else{
			clist->rbnext=plist;
			clist=plist;
		}
		pTemp=pTemp->rbnext;
		nCount++;
	}
	return pHead;	
}



BOOL ApXdata::GetXdata(int nIndex,int& resVal)
{	
	struct resbuf *pTemp;
	int nCount=0;

	if (m_xData != NULL){        
		pTemp=m_xData;
		while(pTemp!=NULL){					
			if(nCount==nIndex){
				if(pTemp->restype==AcDb::kDxfXdInteger16){
					resVal=pTemp->resval.rint;
					return TRUE;
				}
				else return FALSE;
			}
			pTemp=pTemp->rbnext;
			nCount++;
		}			
	}
	return FALSE;
}


BOOL ApXdata::GetXdata(int nIndex,CString& resVal)
{	
	struct resbuf *pTemp;
	int nCount=0;

	if (m_xData != NULL){        
		pTemp=m_xData;
		while(pTemp!=NULL){					
			if(nCount==nIndex){
				if(pTemp->restype==AcDb::kDxfXdAsciiString){
					resVal = pTemp->resval.rstring;		// x64...
					return TRUE;
				}
				else return FALSE;
			}
			pTemp=pTemp->rbnext;
			nCount++;
		}			
	}
	return FALSE;
}

BOOL ApXdata::GetXdata(int nIndex,AcGePoint3d& resVal)
{	
	struct resbuf *pTemp;
	int nCount=0;

	if (m_xData != NULL){        
		pTemp=m_xData;
		
		pTemp=m_xData;
		while(pTemp!=NULL){		
			if(nCount==nIndex){
				if(pTemp->restype==AcDb::kDxfXdXCoord){
					resVal.x=pTemp->resval.rpoint[0];
					resVal.y=pTemp->resval.rpoint[1];
					resVal.z=pTemp->resval.rpoint[2];

					return TRUE;
				}
				else return FALSE;
			}
			nCount++;
			pTemp=pTemp->rbnext;
		}			
	}
	return FALSE;
}

void ApXdata::AddXdata(struct resbuf* xData)
{	
	if(xData==NULL) return;

	m_pLast->rbnext=xData;
	m_pLast=GetLast();
	
}


void ApXdata::AddXdata(double resVal)
{	
	struct resbuf *pTemp;
	if(m_xData==NULL || m_pLast==NULL) return;    

	pTemp=ads_newrb(AcDb::kDxfXdReal);    
	pTemp->resval.rreal=resVal;
	m_pLast->rbnext=pTemp;
	m_pLast=pTemp;
 
}

void ApXdata::AddXdata(int resVal)
{
	struct resbuf *pTemp;
	if(m_xData==NULL || m_pLast==NULL) return;    

	pTemp=ads_newrb(AcDb::kDxfXdInteger16);    
	pTemp->resval.rint=(short)resVal;
	m_pLast->rbnext=pTemp;
	m_pLast=pTemp;
}

 //-- by iknow... 2006.6.11 --// unicode 지원
void ApXdata::AddXdata(CString resString)
{
	struct resbuf *pTemp;
	if(m_xData==NULL || m_pLast==NULL) return;    

	pTemp=ads_newrb(AcDb::kDxfXdAsciiString);    
	//-- by iknow... 2006.6.11 --// unicode 지원
    pTemp->resval.rstring = (TCHAR*) malloc( (_tcslen(resString) + 1) * sizeof(TCHAR));
    _tcscpy(pTemp->resval.rstring, resString);
	
	m_pLast->rbnext=pTemp;
	m_pLast=pTemp;
}


void ApXdata::AddXdata(AcGePoint3d pt)
{
	struct resbuf *pTemp;
	if(m_xData==NULL || m_pLast==NULL) return;    
	
	pTemp= ads_newrb(AcDb::kDxfXdXCoord);    
    pTemp->resval.rpoint[0]=pt.x;
	pTemp->resval.rpoint[1]=pt.y;
	pTemp->resval.rpoint[2]=pt.z;
	
	m_pLast->rbnext=pTemp;
	m_pLast=pTemp;
    
}

void ApXdata::AddXdata(ads_point pt)
{
	struct resbuf *pTemp;
	if(m_xData==NULL || m_pLast==NULL) return;    
	
	pTemp= ads_newrb(AcDb::kDxfXdXCoord);    
    pTemp->resval.rpoint[0]=pt[0];
	pTemp->resval.rpoint[1]=pt[1];
	pTemp->resval.rpoint[2]=pt[2];
	
	m_pLast->rbnext=pTemp;
	m_pLast=pTemp;
    
}


void ApXdata::PrintXdata()
{
	struct resbuf *pTemp;
	int nCount=0;
	if (m_xData != NULL) {      
		pTemp=m_xData;
		while(pTemp!=NULL){		
			switch(pTemp->restype){
			case AcDb::kDxfXdXCoord:				
				ads_printf(_T("\n%d : (%d . (%f,%f,%f))"), nCount,pTemp->restype,	
						   pTemp->resval.rpoint[0],pTemp->resval.rpoint[1],pTemp->resval.rpoint[2]);
				break;
			case AcDb::kDxfXdReal:
				ads_printf(_T("\n%d : (%d . %f)"), nCount,pTemp->restype, pTemp->resval.rreal);		
				break;
			case AcDb::kDxfXdInteger16:
				ads_printf(_T("\n%d : (%d . %d)"), nCount,pTemp->restype, pTemp->resval.rint);		
				break;
			case AcDb::kDxfXdAsciiString:
				ads_printf(_T("\n%d : (%d . \"%s\")"), nCount,pTemp->restype, pTemp->resval.rstring);		
					break;

			}
			pTemp=pTemp->rbnext;
			nCount++;
				        
		}		
	} else {
#ifndef ENG_MODE
		ads_printf(_T("\nXDATA 정보가 없습니다."));	
#else
		ads_printf(_T("\nThere is no an Infomation for XDATA."));	
#endif
	}
}
